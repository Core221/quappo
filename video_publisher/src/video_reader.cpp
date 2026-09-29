#include "video_publisher/video_reader.hpp"

VideoReader::VideoReader():Node("video_reader"), playbackState_(false),  currentFrame_(0){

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
    fps_ = cap_.get(cv::CAP_PROP_FPS);
    cap_.set(cv::CAP_PROP_POS_FRAMES, currentFrame_);
}

void VideoReader::setCurrentFrame(size_t framePosition){
    currentFrame_ = framePosition;
    cap_.set(cv::CAP_PROP_POS_FRAMES, currentFrame_);
}



/*
void VideoReader::onSetPlayingReceived(const quappo_msgs::msg::SetPlaying::SharedPtr message){
    std::cout << "SetPlayingRecieved: " << message->playing << std::endl; 
    playbackState_ = message->playing;
    publishState();
    if(playbackState_){
        if (playbackThread_.joinable()){
            playbackThread_.join();
            std::cout << "End Playback thread" << std::endl;
        }
        std::cout << "Start Playback thread" << std::endl;
        playbackThread_ = std::thread(&VideoReader::publishFrames, this);        
    }else{
        if (playbackThread_.joinable()){
            playbackThread_.join();
            std::cout << "End Playback thread" << std::endl;
        }
            
    }
}
*/

//Publisher

void VideoReader::publishState(){
    quappo_msgs::msg::State message;
    message.playing = playbackState_;
    statePublisher_->publish(message);
}


void VideoReader::publishFrames(){
    startTimePlayback_ = std::chrono::steady_clock::now();
    size_t startFrame = currentFrame_;
    bool isFirstFrame = true;
    while(playbackState_){
        cv::Mat frame;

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

        if(isFirstFrame){
            isFirstFrame = false;
        }else{
            std::this_thread::sleep_until(startTimePlayback_ + std::chrono::duration_cast<std::chrono::steady_clock::duration>(
                std::chrono::duration<double>(static_cast<double>(currentFrame_ - startFrame) / fps_)
            ));
        }
        
        imageRawPublisher_->publish(*msg_.get());
        currentFrame_++;
        if (!playbackState_)
            break;
    }

}


//Service Callback

void VideoReader::resetCallback(const std::shared_ptr<quappo_msgs::srv::Reset::Request> request, 
    std::shared_ptr<quappo_msgs::srv::Reset::Response> response){

}

void VideoReader::seekFrameCallback(const std::shared_ptr<quappo_msgs::srv::SeekFrame::Request> request, 
    std::shared_ptr<quappo_msgs::srv::SeekFrame::Response> response){

}

void VideoReader::setPlayingCallback(const std::shared_ptr<quappo_msgs::srv::SetPlaying::Request> request, 
    std::shared_ptr<quappo_msgs::srv::SetPlaying::Response> response){
    std::cout << "SetPlayingRecieved: " << request->playing << std::endl; 
    playbackState_ = request->playing;
    publishState();
    if(playbackState_){
        if (playbackThread_.joinable()){
            playbackThread_.join();
            std::cout << "End Playback thread" << std::endl;
        }
        std::cout << "Start Playback thread" << std::endl;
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

}

void VideoReader::setVideoPathCallback(const std::shared_ptr<quappo_msgs::srv::SetVideoPath::Request> request, 
    std::shared_ptr<quappo_msgs::srv::SetVideoPath::Response> response){
    std::cout << "setVideoPath recieved: " << request->video_path << std::endl; 
    this->loadVideo(request->video_path);
    response->success = true;

}