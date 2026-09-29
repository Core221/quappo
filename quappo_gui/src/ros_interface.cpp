#include "quappo_gui/ros_interface.hpp"


RosInterface::RosInterface(): Node("ros_interface"){

    //Subscriptions
    currentFrameSubscription_ = this->create_subscription<quappo_msgs::msg::CurrentFrame>("/video/current_frame", 10,
        std::bind(&RosInterface::onCurrentFrameReceived, this, std::placeholders::_1));
    infoSubscription_ = this->create_subscription<quappo_msgs::msg::Info>("/video/info", 10,
        std::bind(&RosInterface::onInfoReceived, this, std::placeholders::_1));
    stateSubscription_ = this->create_subscription<quappo_msgs::msg::State>("/video/state", 10,
        std::bind(&RosInterface::onStateReceived, this, std::placeholders::_1));
    imageRawSubscription_ = this->create_subscription<sensor_msgs::msg::Image>("/video/image_raw", 10,
        std::bind(&RosInterface::onImageRawReceived, this, std::placeholders::_1));
    
    //Clients
    resetClient_ = this->create_client<quappo_msgs::srv::Reset>("/video/reset");
    seekFrameClient_ = this->create_client<quappo_msgs::srv::SeekFrame>("/video/seekFrame");
    setPlayingClient_ = this->create_client<quappo_msgs::srv::SetPlaying>("/video/setPlaying");
    setSpeedClient_ = this->create_client<quappo_msgs::srv::SetSpeed>("/video/setSpeed");
    setVideoPathClient_ = this->create_client<quappo_msgs::srv::SetVideoPath>("/video/setVideoPath");

    //Qt Connects
    connect(this, &RosInterface::stateChanged, &jitterBuffer_, &JitterBuffer::startStopPlaying);
    connect(&jitterBuffer_,&JitterBuffer::showNextFrame, this, &RosInterface::showNextFrame);
    

}

// Subscriber Callbacks

void RosInterface::onCurrentFrameReceived(const quappo_msgs::msg::CurrentFrame::SharedPtr message){
    emit currentFrameChanged(message->current_frame, message->current_time);
}

void RosInterface::onInfoReceived(const quappo_msgs::msg::Info::SharedPtr message){
    emit infoChanged(message->total_frames, message->total_time);
}

void RosInterface::onStateReceived(const quappo_msgs::msg::State::SharedPtr message){
    std::cout << "State Received from video player" << std::endl;
    emit stateChanged(message->playing);
}


void RosInterface::onImageRawReceived(const sensor_msgs::msg::Image::SharedPtr message){
    try {
        cv_bridge::CvImageConstPtr cv_ptr = cv_bridge::toCvShare(message, "rgb8");
        QImage image(cv_ptr->image.data, cv_ptr->image.cols, cv_ptr->image.rows, static_cast<int>(cv_ptr->image.step), QImage::Format_RGB888);
        double playTime = static_cast<double>(message->header.stamp.sec) + static_cast<double>(message->header.stamp.nanosec) / 1e9;
        jitterBuffer_.pushFrame(image.copy(), playTime);
    } catch (const cv_bridge::Exception& e) {
        RCLCPP_ERROR(this->get_logger(), "cv_bridge exception: %s", e.what());
    }
}


// Client Functions

void RosInterface::requestReset(){
    if (!resetClient_->wait_for_service(std::chrono::milliseconds(100))) {
        RCLCPP_WARN(this->get_logger(), "Reset service not available");
        return;
    }
    auto request = std::make_shared<quappo_msgs::srv::Reset::Request>();
    request->reset = true;
    resetClient_->async_send_request(request);
    //jitterBuffer_.clearBuffer();
}

void RosInterface::requestSeekFrame(int64_t frame){
    if (!seekFrameClient_->wait_for_service(std::chrono::milliseconds(100))) {
        RCLCPP_WARN(this->get_logger(), "Seek service not available");
        return;
    }
    auto request = std::make_shared<quappo_msgs::srv::SeekFrame::Request>();
    request->frame = frame;
    seekFrameClient_->async_send_request(request);
    //jitterBuffer_.clearBuffer();
}

void RosInterface::requestSetPlaying(bool playing){
    if (!setPlayingClient_->wait_for_service(std::chrono::milliseconds(100))) {
        RCLCPP_WARN(this->get_logger(), "SetPlaying service not available");
        return;
    }
    auto request = std::make_shared<quappo_msgs::srv::SetPlaying::Request>();
    request->playing = playing;
    request->additional_frames = int(jitterBuffer_.getFreeBufferSpace()/2);
    setPlayingClient_->async_send_request(request);
}

void RosInterface::requestSetSpeed(double speed){
    if (!setSpeedClient_->wait_for_service(std::chrono::milliseconds(100))) {
        RCLCPP_WARN(this->get_logger(), "SetSpeed service not available");
        return;
    }
    auto request = std::make_shared<quappo_msgs::srv::SetSpeed::Request>();
    request->speed = speed;
    setSpeedClient_->async_send_request(request);
}

void RosInterface::requestVideoPath(std::string videoPath){
    std::cout << "Video Path is:" << videoPath << std::endl;
    if(!setVideoPathClient_->wait_for_service(std::chrono::milliseconds(100))){
        RCLCPP_WARN(this->get_logger(),"SetVideoPath service not available");
        return;
    }
    auto request = std::make_shared<quappo_msgs::srv::SetVideoPath::Request>();
    request->video_path = videoPath;
    setVideoPathClient_->async_send_request(request);
    
}



//Qt Functions: JitterBuffer -> Ros Interface

void RosInterface::showNextFrame(const QImage& image){
    emit imageRawChanged(image);
}
