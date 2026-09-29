#include "quappo_gui/jitter_buffer.hpp"


JitterBuffer::JitterBuffer(): MAX_QUEUE_(50), sendDirect_(true), playbackState_(false),  firstTimeFrame_(0.0), clearBuffer_(false){
    

}

void JitterBuffer::clearBuffer(){
    clearBuffer_ = true;
}


void JitterBuffer::pushFrame(const QImage& frame, double playTime){
    if(buffer_.size() >= MAX_QUEUE_){
        std::cout << "Package dropped" << std::endl;
        return;
    }
    buffer_.push(VideoFrame{frame, playTime});

}

QImage JitterBuffer::popFrame(){
    QImage img;
    if(buffer_.empty()){
        std::cout << "Buffer is empty" << std::endl;
        return img;
    }
    std::cout << "Current Time: " << buffer_.front().playTime << "; Buffersize: " << buffer_.size() << std::endl;
    img = buffer_.front().frame;
    buffer_.pop();
    return img;
}

void JitterBuffer::startStopPlaying(bool state){
    playbackState_ = state;
    if(state){
        playbackThread_ = std::thread(&JitterBuffer::startPlayback, this);        
    }else{
        sendDirect_=true;
        if (playbackThread_.joinable()){
            playbackThread_.join();
        }
            
    }

}

void JitterBuffer::startPlayback(){
    while(playbackState_){
        if(clearBuffer_){
            buffer_ = std::queue<VideoFrame>();
            clearBuffer_ = false;
            continue;
        }

        if(buffer_.empty() || (buffer_.size() < 15 && sendDirect_)){
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
            continue;
        }
        if(sendDirect_){
            std::cout << "Now" << std::endl;
            sendDirect_ = false;
            firstTimeFrame_ = buffer_.front().playTime;
            startTimePlayback_ = std::chrono::steady_clock::now();
            emit showNextFrame(this->popFrame()); //Publish first frame immediatly           
        }else{
            //compute next publish time dependend on last publish and remaining time between frames
            nextPublishTime_ = startTimePlayback_ + 
                std::chrono::duration_cast<std::chrono::steady_clock::duration>(std::chrono::duration<double>(buffer_.front().playTime - firstTimeFrame_));
            
            const auto now = std::chrono::steady_clock::now();
            if (now - nextPublishTime_ > std::chrono::seconds(1)) {
                buffer_.pop();
                continue;
}
            std::this_thread::sleep_until(nextPublishTime_);

            emit showNextFrame(this->popFrame());   //Publish next frame

            if (!playbackState_){
                break;
            }
            
        }
    }
   
}

size_t JitterBuffer::getFreeBufferSpace(){
    return MAX_QUEUE_ - buffer_.size();
}