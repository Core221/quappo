#include "quappo/tracker/simple_tracker.hpp"

SimpleTracker::SimpleTracker():
    SimpleTracker(MaskConfig{})
{
}

SimpleTracker::SimpleTracker(const MaskConfig& config): 
    BaseTracker(),
    mask_creator_(config),
    first_frame_(true)
{
}


QHash<QString, QPointF> SimpleTracker::track(const cv::Mat& video_frame, size_t current_position, const Dataset& dataset)
{
    //Get tracking object count
    const std::vector<Sample>& samples = dataset.get_samples();
    

    //Create binary mask from frame
    cv::Mat mask = mask_creator_.process(video_frame);

    //Find contours
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(mask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    
    std::vector<cv::Point2f> new_positions;
    //Get the initial tracking objects
    if(first_frame_){   
        //Get biggest Objects from left to right
        new_positions = get_initial_object_position(samples.size(), contours);
        first_frame_ = false;
    }else{
        //Map new objects to closest objects from last position
        new_positions = closest_proximity(contours);
    }

    //Don't overwrite points set by the user
    QHash<QString, QPointF> result;
    for (size_t i = 0; i < samples.size(); i++) {
        if (samples[i].get_manually_set(current_position)){
            new_positions[i] = cv::Point2f(samples[i].get_coordinate(current_position).x(), samples[i].get_coordinate(current_position).y());
            continue;
        }
        result.insert(samples[i].get_id(), QPointF(new_positions[i].x, new_positions[i].y));
    }
    last_positions_ = new_positions;
    
    return result;
}

std::vector<cv::Point2f> SimpleTracker::get_initial_object_position(size_t N, const std::vector<std::vector<cv::Point>>& contours)
{
    std::vector<std::vector<cv::Point>> sorted = contours;
    std::cout << N << std::endl;
    
    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) { 
        return cv::contourArea(a) > cv::contourArea(b); 
    });
    
    if (sorted.size() > N){
        sorted.resize(N);
    } 
    std::sort(sorted.begin(), sorted.end(), [](const auto& a, const auto& b) { 
        return cv::boundingRect(a).x < cv::boundingRect(b).x; 
    });

    std::vector<cv::Point2f> coordinates;
    coordinates.reserve(sorted.size());
    for (const std::vector<cv::Point>& contour : sorted) {
        const cv::Moments m = cv::moments(contour);
        if (m.m00 != 0)
        {
            coordinates.emplace_back(m.m10 / m.m00, m.m01 / m.m00);
        }
    }
    std::cout << "NOW" << std::endl;
    return coordinates;
}

std::vector<cv::Point2f> SimpleTracker::closest_proximity(const std::vector<std::vector<cv::Point>>& contours)
{
    std::vector<cv::Point2f> new_positions;
    new_positions.reserve(last_positions_.size());

    for (size_t i = 0; i < last_positions_.size(); ++i) {

        float smallest_distance = std::numeric_limits<float>::infinity();
        cv::Point2f closest_position;

        for (const std::vector<cv::Point>& contour : contours) {
            const cv::Moments m = cv::moments(contour);
            if (m.m00 == 0){
                continue;
            }
            cv::Point2f center(m.m10 / m.m00, m.m01 / m.m00);
            float distance = cv::norm(center - last_positions_[i]);
            if (distance < smallest_distance) 
            {
                smallest_distance = distance;
                closest_position = center;
            }
        }
        new_positions.push_back(closest_position);
    }
    return new_positions;
}


