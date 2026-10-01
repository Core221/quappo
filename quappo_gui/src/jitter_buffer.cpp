#include "quappo_gui/jitter_buffer.hpp"

JitterBuffer::JitterBuffer(QObject* parent): QObject(parent){
}

JitterBuffer::~JitterBuffer(){
    startStopPlaying(false);
}

void JitterBuffer::pushFrame(QImage frame,int frameNumber,double playTime, uint64_t frameGeneration){
    bool showDirectly = false;
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (buffer_.size() >= MAX_QUEUE) {
            std::cout << "Package dropped" << std::endl;
            return;
        }
        if (!playbackState_ && frameGeneration == frameGeneration_) {
            showDirectly = true;
        } else {
            buffer_.push(VideoFrame{std::move(frame),frameNumber,playTime, frameGeneration});
        }
    }
    if (showDirectly) {
        emit showNextFrame(frame, frameNumber, playTime);
    } else {
        condition_.notify_one();
    }
}

void JitterBuffer::discardOldGenerationFrames(){
    while (!buffer_.empty() && buffer_.front().frameGeneration != frameGeneration_) {
        std::cout << "Discard frame "<< buffer_.front().frameNumber<< " from generation "<< buffer_.front().frameGeneration<< std::endl;
        buffer_.pop();
    }
}

void JitterBuffer::setSpeed(double speed){
    std::lock_guard<std::mutex> lock(mutex_);
    std::cout << "Speed changed in buffer: " << speed << std::endl; 
    speed_ = speed;
}

void JitterBuffer::startStopPlaying(bool state){
    if (state) {
        std::lock_guard<std::mutex> lock(mutex_);
        if (playbackState_) {
            return;
        }
        discardOldGenerationFrames();
         
        if (!buffer_.empty()) {
            firstTimeFrame_ = buffer_.front().playTime;
            hasFirstTimeFrame_ = true;
            startTimePlayback_ = std::chrono::steady_clock::now();
        }
        playbackState_ = true;
        playbackThread_ = std::thread(&JitterBuffer::startPlayback, this);
        emit requestAdditionalFrames(int(MAX_QUEUE/2)-buffer_.size());       
        return;
    }
    {
        std::lock_guard<std::mutex> lock(mutex_);
        playbackState_ = false;
    }
    condition_.notify_all();
    if (playbackThread_.joinable()) {
        playbackThread_.join();
    }
}

void JitterBuffer::clearBuffer(){
    {
        std::lock_guard<std::mutex> lock(mutex_);
        std::queue<VideoFrame> empty;
        std::swap(buffer_, empty);
    }
    condition_.notify_all();
    if(buffer_.size() <= MAX_QUEUE/2){

    }
    emit requestAdditionalFrames(int(MAX_QUEUE/2)-buffer_.size());
    
}

void JitterBuffer::setFrameGeneration(uint64_t frameGeneration){
    std::lock_guard<std::mutex> lock(mutex_);
    frameGeneration_ = frameGeneration;
    hasFirstTimeFrame_ = false;
}

void JitterBuffer::startPlayback(){
    while (true) {
    VideoFrame frame;
    {
        std::unique_lock<std::mutex> lock(mutex_);
        condition_.wait(lock, [this] {
            return !playbackState_ || !buffer_.empty();
        });
        if (!playbackState_) {
            return;
        }

        discardOldGenerationFrames();
        if (buffer_.empty()) {
            continue;
        }
        frame = std::move(buffer_.front());
        buffer_.pop();
        if (!hasFirstTimeFrame_) {
            firstTimeFrame_ = frame.playTime;
            hasFirstTimeFrame_ = true;
            startTimePlayback_ = std::chrono::steady_clock::now();
        }
    }
    const auto targetTime = startTimePlayback_ + 
        std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<double>((frame.playTime - firstTimeFrame_) / speed_));
    std::this_thread::sleep_until(targetTime);
    {
        std::lock_guard<std::mutex> lock(mutex_);
        if (!playbackState_) {
            return;
        }

        if (frame.frameGeneration != frameGeneration_) {
            continue;
        }
    }
    std::cout << "Current Time: " << buffer_.front().playTime << "; Buffer size: " << buffer_.size() << std::endl;
    emit showNextFrame(frame.frame, frame.frameNumber, frame.playTime);
}

}
