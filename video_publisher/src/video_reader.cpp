#include "video_publisher/video_reader.hpp"

VideoReader::VideoReader(): Node("video_reader"){

    //Publisher
    infoPublisher_ = this->create_publisher<quappo_msgs::msg::Info>("/video/info",10);
    statePublisher_ = this->create_publisher<quappo_msgs::msg::State>("/video/state",10);
    videoFramePublisher_ = this->create_publisher<quappo_msgs::msg::VideoFrame>("video/frame", 10);

    //Services
    requestFramesService_ = this->create_service<quappo_msgs::srv::RequestFrames>("/video/request_frames", 
        std::bind(&VideoReader::requestFramesCallback, this, std::placeholders::_1, std::placeholders::_2));
    resetService_ = this->create_service<quappo_msgs::srv::Reset>("/video/reset", 
        std::bind(&VideoReader::resetCallback, this, std::placeholders::_1, std::placeholders::_2));
    seekFrameService_ = this->create_service<quappo_msgs::srv::SeekFrame>("/video/seekFrame", 
        std::bind(&VideoReader::seekFrameCallback, this, std::placeholders::_1, std::placeholders::_2));
    setPlayingService_ = this->create_service<quappo_msgs::srv::SetPlaying>("/video/setPlaying", 
        std::bind(&VideoReader::setPlayingCallback, this, std::placeholders::_1, std::placeholders::_2));
    setSpeedService_ = this->create_service<quappo_msgs::srv::SetSpeed>("/video/setSpeed", 
        std::bind(&VideoReader::setSpeedCallback, this, std::placeholders::_1, std::placeholders::_2));
    setVideoPathService_= this->create_service<quappo_msgs::srv::SetVideoPath>("/video/setVideoPath", 
        std::bind(&VideoReader::setVideoPathCallback, this, std::placeholders::_1, std::placeholders::_2));  
    
    playbackTimer_ = this->create_wall_timer(std::chrono::milliseconds(1), std::bind(&VideoReader::playbackTimerCallback, this));
    nextFrameTime_ = std::chrono::steady_clock::now();
}

void VideoReader::loadVideo(const std::string& path){
    playing_ = false;
    videoCapture_.release();

    videoLoaded_ = false;
    currentFrame_ = 0;
    totalFrames_ = 0;

    videoPath_ = path;

    videoCapture_.open(videoPath_);

    if (!videoCapture_.isOpened()){
        RCLCPP_ERROR(this->get_logger(), "Could not open video: %s", videoPath_.c_str());
        return;
    }

    fps_ = videoCapture_.get(cv::CAP_PROP_FPS);

    totalFrames_ = static_cast<std::size_t>(videoCapture_.get(cv::CAP_PROP_FRAME_COUNT));
    width_ = static_cast<int>(videoCapture_.get(cv::CAP_PROP_FRAME_WIDTH));
    height_ = static_cast<int>(videoCapture_.get(cv::CAP_PROP_FRAME_HEIGHT));

    if (fps_ <= 0.0){
        RCLCPP_ERROR(this->get_logger(),"Invalid FPS: %f",fps_);
        videoCapture_.release();
        return;
    }

    updateFrameTiming();
    cv::Mat frame;
    if (!videoCapture_.read(frame)){
        RCLCPP_ERROR(this->get_logger(),"Could not read first frame.");
        videoCapture_.release();
        return;
    }

    currentFrame_ = 0;
    videoLoaded_ = true;

    quappo_msgs::msg::VideoFrame message;
    message.header.stamp = this->get_clock()->now();
    message.frame_number = currentFrame_;
    message.video_time = static_cast<double>(currentFrame_) / fps_;
    message.frame_generation = frameGeneration_;
    message.image = *cv_bridge::CvImage(std_msgs::msg::Header{},sensor_msgs::image_encodings::BGR8,frame).toImageMsg();
    videoFramePublisher_->publish(message);

    publishInfo();
    publishState();
}

void VideoReader::setCurrentFrame(size_t framePosition){
    std::cout << "Publish Frame" << std::endl;
    if (!videoLoaded_)
        return;

    if (totalFrames_ == 0)
        return;

    if (framePosition >= totalFrames_){
        framePosition = totalFrames_ - 1;
    }

    videoCapture_.set(cv::CAP_PROP_POS_FRAMES, static_cast<double>(framePosition));
    cv::Mat frame;
    if (!videoCapture_.read(frame)){
        RCLCPP_ERROR(this->get_logger(),"Could not read frame %zu.",framePosition);
        return;
    }
    currentFrame_ = framePosition;

    quappo_msgs::msg::VideoFrame message;
    message.header.stamp = this->get_clock()->now();
    message.frame_number = currentFrame_;
    message.video_time = static_cast<double>(currentFrame_) / fps_;
    message.frame_generation = frameGeneration_;
    message.image = *cv_bridge::CvImage(std_msgs::msg::Header{},sensor_msgs::image_encodings::BGR8,frame).toImageMsg();
    videoFramePublisher_->publish(message);

    nextFrameTime_ = std::chrono::steady_clock::now() + std::chrono::duration_cast<std::chrono::steady_clock::duration>(frameDuration_);
    publishState();
}

void VideoReader::setSpeed(double speed){
     if (speed <= 0.0){
        RCLCPP_WARN(this->get_logger(), "Speed must be greater than 0.");
        return;
    }
    speed_ = speed;
    updateFrameTiming();
    publishState();
    nextFrameTime_ = std::chrono::steady_clock::now() + std::chrono::duration_cast<std::chrono::steady_clock::duration>(frameDuration_);
}

void VideoReader::updateFrameTiming(){
    if (fps_ <= 0.0)
        return;
    const double secondsPerFrame = 1.0 / (fps_ * speed_);
    frameDuration_ = std::chrono::duration<double>(secondsPerFrame);
}

void VideoReader::setFrameGeneration(uint frameGeneration){
    frameGeneration_ = frameGeneration;
}

//Publisher

void VideoReader::playbackTimerCallback(){
    if (!videoLoaded_ || !playing_)
        return;

    const auto now = std::chrono::steady_clock::now();
    if (additionalFrames_ > 0){
        publishFrame();
        additionalFrames_--;
        return;
    }

    if (now < nextFrameTime_)
        return;
    publishFrame();
    nextFrameTime_ += std::chrono::duration_cast<std::chrono::steady_clock::duration>(frameDuration_);
    if (now > nextFrameTime_){
        nextFrameTime_ = now + std::chrono::duration_cast<std::chrono::steady_clock::duration>(frameDuration_);;
    }

}

void VideoReader::publishFrame(){
    if (!videoLoaded_)
        return;

    cv::Mat frame;
    if (!videoCapture_.read(frame)){
        playing_ = false;
        publishState();
        return;
    }
    currentFrame_++;

    quappo_msgs::msg::VideoFrame message;
    message.header.stamp = this->get_clock()->now();
    message.frame_number = currentFrame_;
    message.video_time = static_cast<double>(currentFrame_) / fps_;
    message.frame_generation = frameGeneration_;
    message.image = *cv_bridge::CvImage(std_msgs::msg::Header{},sensor_msgs::image_encodings::BGR8,frame).toImageMsg();
    videoFramePublisher_->publish(message);
}


void VideoReader::publishInfo(){
    if (!videoLoaded_)
        return;

    quappo_msgs::msg::Info message;

    message.fps = fps_;
    message.total_frames = totalFrames_;
    message.width = width_;
    message.height = height_;
    message.total_time = totalFrames_ / fps_;
    message.video_path = videoPath_;

    infoPublisher_->publish(message);
}

void VideoReader::publishState(){
    quappo_msgs::msg::State message;

    message.playing = playing_;
    message.speed = speed_;

    statePublisher_->publish(message);
}

//Service Callback

void VideoReader::resetCallback(const std::shared_ptr<quappo_msgs::srv::Reset::Request> request, 
    std::shared_ptr<quappo_msgs::srv::Reset::Response> response){
    std::cout << "Reset requested" << std::endl;
    (void)request;
    (void)response;

    if (!videoLoaded_)
        return;
    playing_ = false;
    setFrameGeneration(request->frame_generation);
    setCurrentFrame(0);
    publishState();
}

void VideoReader::seekFrameCallback(const std::shared_ptr<quappo_msgs::srv::SeekFrame::Request> request, 
    std::shared_ptr<quappo_msgs::srv::SeekFrame::Response> response){
    std::cout << "seekFrame requested" << std::endl;
    (void)response;

    if (!videoLoaded_)
        return;

    setFrameGeneration(request->frame_generation);
    setCurrentFrame(request->frame);
}

void VideoReader::setPlayingCallback(const std::shared_ptr<quappo_msgs::srv::SetPlaying::Request> request, 
    std::shared_ptr<quappo_msgs::srv::SetPlaying::Response> response){
    std::cout << "SetPlayingRecieved: " << request->playing << std::endl; 
    (void)response;
    if (request->playing && !videoLoaded_) {
        RCLCPP_WARN(this->get_logger(), "Cannot start playback: no video loaded.");
        return;
    }
    playing_ = request->playing;

    if (playing_){
        nextFrameTime_ = std::chrono::steady_clock::now() + std::chrono::duration_cast<std::chrono::steady_clock::duration>(frameDuration_);
    }
    publishState();
}

void VideoReader::setSpeedCallback(const std::shared_ptr<quappo_msgs::srv::SetSpeed::Request> request, 
    std::shared_ptr<quappo_msgs::srv::SetSpeed::Response> response){
    std::cout << "Set Speed requested" << std::endl;
    (void)response;
    setFrameGeneration(request->frame_generation);
    setSpeed(request->speed);
}

void VideoReader::setVideoPathCallback(const std::shared_ptr<quappo_msgs::srv::SetVideoPath::Request> request, 
    std::shared_ptr<quappo_msgs::srv::SetVideoPath::Response> response){
    std::cout << "Set Video Path requested" << std::endl;
    (void)response;
    loadVideo(request->video_path);
}

void VideoReader::requestFramesCallback(const std::shared_ptr<quappo_msgs::srv::RequestFrames::Request> request, 
    std::shared_ptr<quappo_msgs::srv::RequestFrames::Response> response){
    (void)response;
    additionalFrames_ = request->additional_frames;
}