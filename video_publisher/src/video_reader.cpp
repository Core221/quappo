#include "video_publisher/video_reader.hpp"

VideoReader::VideoReader():
    Node("video_reader"), 
    playbackState_(false), 
    fps_(0), 
    currentFrame_(0), 
    currentSpeed_(0), 
    totalFrames_(0), 
    totalTime_(0), 
    frameSeeked_(false),
    sendAdditionalFrames_(0)
{

    //Publisher
    currentFramePublisher_ = this->create_publisher<quappo_msgs::msg::CurrentFrame>("/video/current_frame",10);
    infoPublisher_ = this->create_publisher<quappo_msgs::msg::Info>("/video/info",10);
    statePublisher_ = this->create_publisher<quappo_msgs::msg::State>("/video/state",10);
    imageRawPublisher_ = this->create_publisher<sensor_msgs::msg::Image>("video/image_raw", 10);

    //Services
    resetService_ = this->create_service<quappo_msgs::srv::Reset>("/video/reset", 
        std::bind(&VideoReader::resetCallback, this, std::placeholders::_1, std::placeholders::_2));
    seekFrameService_ = this->create_service<quappo_msgs::srv::SeekFrame>("/video/seekFrame", 
        std::bind(&VideoReader::seekFrameCallback, this, std::placeholders::_1, std::placeholders::_2));
    setPlayingService_ = this->create_service<quappo_msgs::srv::SetPlaying>("/video/setPlaying", 
        std::bind(&VideoReader::setPlayingCallback, this, std::placeholders::_1, std::placeholders::_2));
    setSpeedService_ = this->create_service<quappo_msgs::srv::SetSpeed>("/video/setSeed", 
        std::bind(&VideoReader::setSpeedCallback, this, std::placeholders::_1, std::placeholders::_2));
    setVideoPathService_= this->create_service<quappo_msgs::srv::SetVideoPath>("/video/setVideoPath", 
        std::bind(&VideoReader::setVideoPathCallback, this, std::placeholders::_1, std::placeholders::_2));  
    
}

void VideoReader::loadVideo(std::string path){
    cap_.open(path);
    if (!cap_.isOpened()) {
        RCLCPP_ERROR(this->get_logger(), "Could not open video file!");
    }
    this->setCurrentFrame(0);
    fps_ = cap_.get(cv::CAP_PROP_FPS);
    totalFrames_ = int(cap_.get(cv::CAP_PROP_FRAME_COUNT));
    totalTime_ = totalFrames_/fps_;

    this->publishInfo();
}

void VideoReader::setCurrentFrame(size_t framePosition){
    currentFrame_ = framePosition;
    frameSeeked_ = true;
    this->publishCurrentFrame();
}

void VideoReader::setSpeed(double speed){
    currentSpeed_ = speed;
}



//Publisher

void VideoReader::publishFrame(){
    cv::Mat frame;
    if (!cap_.read(frame)) {
        RCLCPP_ERROR(this->get_logger(), "Could not read frame!");
    }
    std_msgs::msg::Header header;
    double videoTime = currentFrame_ / fps_;
    header.stamp.sec = static_cast<int32_t>(videoTime);
    header.stamp.nanosec = static_cast<uint32_t>((videoTime - static_cast<double>(header.stamp.sec)) * 1e9);
    header.frame_id = "camera";

    msg_ = cv_bridge::CvImage(header, "bgr8", frame).toImageMsg();    
    imageRawPublisher_->publish(*msg_.get());
}

void VideoReader::publishFrames(){
    startTimePlayback_ = std::chrono::steady_clock::now();
    size_t startFrame = currentFrame_;
    while(playbackState_){
        cv::Mat frame;

        if(frameSeeked_){
            cap_.set(cv::CAP_PROP_POS_FRAMES, currentFrame_);
            frameSeeked_ = false;
        }

        if (!cap_.read(frame)) {
            RCLCPP_ERROR(this->get_logger(), "Could not read frame!");
            playbackState_ = false;
            publishState();
            break;
        }

        std_msgs::msg::Header header;
        double videoTime = currentFrame_ / fps_;
        header.stamp.sec = static_cast<int32_t>(videoTime);
        header.stamp.nanosec = static_cast<uint32_t>((videoTime - static_cast<double>(header.stamp.sec)) * 1e9);
        header.frame_id = "camera";

        msg_ = cv_bridge::CvImage(header, "bgr8", frame).toImageMsg();

        if(sendAdditionalFrames_ <= 0){
            sendAdditionalFrames_--;
        }else{
            std::this_thread::sleep_until(startTimePlayback_ + std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                std::chrono::duration<double>(static_cast<double>(currentFrame_ - startFrame) / fps_)
            ));
        }
        
        imageRawPublisher_->publish(*msg_.get());
        this->publishCurrentFrame();
        currentFrame_++;
        if (!playbackState_)
            break;
    }
}



void VideoReader::publishCurrentFrame(){
    quappo_msgs::msg::CurrentFrame message;
    message.current_frame = currentFrame_;
    message.current_time = currentFrame_/fps_;
    currentFramePublisher_->publish(message);
}

void VideoReader::publishInfo(){
    quappo_msgs::msg::Info message;
    message.total_frames = totalFrames_;
    message.total_time = totalTime_;
    infoPublisher_->publish(message);
}

void VideoReader::publishState(){
    quappo_msgs::msg::State message;
    message.playing = playbackState_;
    statePublisher_->publish(message);
}

//Service Callback

void VideoReader::resetCallback(const std::shared_ptr<quappo_msgs::srv::Reset::Request> request, 
    std::shared_ptr<quappo_msgs::srv::Reset::Response> response){
    std::cout << "reset recieved: " << request->reset << std::endl; 
    if (request->reset){
        playbackState_ = false;
        this->publishState();
        this->setSpeed(1.0);
        this->setCurrentFrame(0);
        this->publishCurrentFrame();
        this->publishFrame();
    }
    response->success = true;
}

void VideoReader::seekFrameCallback(const std::shared_ptr<quappo_msgs::srv::SeekFrame::Request> request, 
    std::shared_ptr<quappo_msgs::srv::SeekFrame::Response> response){

    std::cout << "seekFrame recieved: " << request->frame << std::endl; 
    this->setCurrentFrame(request->frame);
    response->success = true;
}

void VideoReader::setPlayingCallback(const std::shared_ptr<quappo_msgs::srv::SetPlaying::Request> request, 
    std::shared_ptr<quappo_msgs::srv::SetPlaying::Response> response){
    std::cout << "SetPlayingRecieved: " << request->playing << std::endl; 
    playbackState_ = request->playing;
    sendAdditionalFrames_ = request->additional_frames;
    publishState();
    if(playbackState_){
        if (playbackThread_.joinable()){
            playbackThread_.join();
            std::cout << "End Playback thread" << std::endl;
        }
        std::cout << "Start Playback thread" << std::endl;
        response->success = true;
        playbackThread_ = std::thread(&VideoReader::publishFrames, this);        
    }else{
        if (playbackThread_.joinable()){
            playbackThread_.join();
            std::cout << "End Playback thread" << std::endl;
        }
    }
}

void VideoReader::setSpeedCallback(const std::shared_ptr<quappo_msgs::srv::SetSpeed::Request> request, 
    std::shared_ptr<quappo_msgs::srv::SetSpeed::Response> response){
    std::cout << "setSpeed recieved: " << request->speed << std::endl; 
    this->setSpeed(request->speed);
    response->success = true;
}

void VideoReader::setVideoPathCallback(const std::shared_ptr<quappo_msgs::srv::SetVideoPath::Request> request, 
    std::shared_ptr<quappo_msgs::srv::SetVideoPath::Response> response){
    std::cout << "setVideoPath recieved: " << request->video_path << std::endl; 
    this->loadVideo(request->video_path);
    response->success = true;

}