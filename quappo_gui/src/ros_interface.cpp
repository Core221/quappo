#include "quappo_gui/ros_interface.hpp"


RosInterface::RosInterface(): Node("ros_interface"), frameGeneration_(0){

    //Subscriptions
    infoSubscription_ = this->create_subscription<quappo_msgs::msg::Info>("/video/info", 10,
        std::bind(&RosInterface::onInfoReceived, this, std::placeholders::_1));
    stateSubscription_ = this->create_subscription<quappo_msgs::msg::State>("/video/state", 10,
        std::bind(&RosInterface::onStateReceived, this, std::placeholders::_1));
    videoFrameSubscription_ = this->create_subscription<quappo_msgs::msg::VideoFrame>("/video/frame", 10,
        std::bind(&RosInterface::onVideoFrameReceived, this, std::placeholders::_1));
    
    //Clients
    requestFramesClient_ = this->create_client<quappo_msgs::srv::RequestFrames>("/video/request_frames");
    resetClient_ = this->create_client<quappo_msgs::srv::Reset>("/video/reset");
    seekFrameClient_ = this->create_client<quappo_msgs::srv::SeekFrame>("/video/seekFrame");
    setPlayingClient_ = this->create_client<quappo_msgs::srv::SetPlaying>("/video/setPlaying");
    setSpeedClient_ = this->create_client<quappo_msgs::srv::SetSpeed>("/video/setSpeed");
    setVideoPathClient_ = this->create_client<quappo_msgs::srv::SetVideoPath>("/video/setVideoPath");

    //Qt Connects
    connect(this, &RosInterface::stateChanged, &jitterBuffer_, &JitterBuffer::startStopPlaying);
    connect(this, &RosInterface::speedChanged, &jitterBuffer_, &JitterBuffer::setSpeed);
    connect(&jitterBuffer_,&JitterBuffer::showNextFrame, this, &RosInterface::showNextFrame);
    connect(&jitterBuffer_,&JitterBuffer::requestAdditionalFrames, this, &RosInterface::requestAdditionalFrames);
    

}

// Subscriber Callbacks


void RosInterface::onInfoReceived(const quappo_msgs::msg::Info::SharedPtr message){
    emit infoChanged(message->total_frames, message->total_time);
}

void RosInterface::onStateReceived(const quappo_msgs::msg::State::SharedPtr message){
    //std::cout << "State Received from video player" << std::endl;
    emit stateChanged(message->playing);
    emit speedChanged(message->speed);
}


void RosInterface::onVideoFrameReceived(const quappo_msgs::msg::VideoFrame::SharedPtr message){
    //std::cout << "New Frame received" << std::endl;
    try {
        const auto& img = message->image;
        QImage image(img.data.data(), static_cast<int>(img.width), static_cast<int>(img.height), static_cast<int>(img.step), QImage::Format_BGR888);
        jitterBuffer_.pushFrame(image.copy(), message->frame_number, message->video_time, message->frame_generation);
    } catch (const cv_bridge::Exception& e) {
        RCLCPP_ERROR(this->get_logger(), "cv_bridge exception: %s", e.what());
    }
}


// Client Functions

void RosInterface::requestAdditionalFrames(int64_t additionalFrames){
    if (!requestFramesClient_->wait_for_service(std::chrono::milliseconds(100))) {
        RCLCPP_WARN(this->get_logger(), "Reset service not available");
        return;
    }
    auto request = std::make_shared<quappo_msgs::srv::RequestFrames::Request>();
    request->additional_frames = additionalFrames;
    requestFramesClient_->async_send_request(request);
}

void RosInterface::requestReset(){
    frameGeneration_++;
    if (!resetClient_->wait_for_service(std::chrono::milliseconds(100))) {
        RCLCPP_WARN(this->get_logger(), "Reset service not available");
        return;
    }
    auto request = std::make_shared<quappo_msgs::srv::Reset::Request>();
    request->reset = true;
    request->frame_generation = frameGeneration_;
    resetClient_->async_send_request(request);
    jitterBuffer_.setFrameGeneration(frameGeneration_);
    jitterBuffer_.clearBuffer();
}

void RosInterface::requestSeekFrame(int64_t frame){
    frameGeneration_++;
    if (!seekFrameClient_->wait_for_service(std::chrono::milliseconds(100))) {
        RCLCPP_WARN(this->get_logger(), "Seek service not available");
        return;
    }
    auto request = std::make_shared<quappo_msgs::srv::SeekFrame::Request>();
    request->frame = frame;
    request->frame_generation = frameGeneration_;
    seekFrameClient_->async_send_request(request);
    jitterBuffer_.setFrameGeneration(frameGeneration_);
    jitterBuffer_.clearBuffer();
}

void RosInterface::requestSetPlaying(bool playing){
    if (!setPlayingClient_->wait_for_service(std::chrono::milliseconds(100))) {
        RCLCPP_WARN(this->get_logger(), "SetPlaying service not available");
        return;
    }
    auto request = std::make_shared<quappo_msgs::srv::SetPlaying::Request>();
    request->playing = playing;
    setPlayingClient_->async_send_request(request);
}

void RosInterface::requestSetSpeed(double speed){
    frameGeneration_++;
    if (!setSpeedClient_->wait_for_service(std::chrono::milliseconds(100))) {
        RCLCPP_WARN(this->get_logger(), "SetSpeed service not available");
        return;
    }
    auto request = std::make_shared<quappo_msgs::srv::SetSpeed::Request>();
    request->speed = speed;
    request->frame_generation = frameGeneration_;
    setSpeedClient_->async_send_request(request);
    jitterBuffer_.setFrameGeneration(frameGeneration_);
    jitterBuffer_.clearBuffer();
}

void RosInterface::requestVideoPath(std::string videoPath){
    if(!setVideoPathClient_->wait_for_service(std::chrono::milliseconds(100))){
        RCLCPP_WARN(this->get_logger(),"SetVideoPath service not available");
        return;
    }
    auto request = std::make_shared<quappo_msgs::srv::SetVideoPath::Request>();
    request->video_path = videoPath;
    setVideoPathClient_->async_send_request(request);
    this->requestReset();
}



//Qt Functions: JitterBuffer -> Ros Interface

void RosInterface::showNextFrame(const QImage& image, int currentFrame, double currentTime){
    emit imageRawChanged(image);
    emit currentFrameChanged(currentFrame, currentTime);

}
