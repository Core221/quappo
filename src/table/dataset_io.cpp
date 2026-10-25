#include "quappo/table/dataset_io.hpp"

DatasetIO::DatasetIO()
{
}

bool DatasetIO::export_csv(const Dataset& dataset, const std::string& file_path) const
{
    std::cout << file_path << std::endl;
    std::ofstream file(file_path);
    if(!file.is_open())
    {
        std::cerr << "Error opening file!" << std::endl;
        return false;
    }
    
    //Header
    file << "frame,time";
    for (const Sample& sample : dataset.get_samples())
    {
        file << "," << sample.get_id() << "_x," << sample.get_id() << "_y";
    }
    file << "\n";

    //Content
    std::size_t frame_count = 0;
    for (const Sample& sample : dataset.get_samples())
    {
        frame_count = std::max(frame_count, sample.size());
    }
    for (std::size_t i = 0; i < frame_count; i++)
    {
        file << i << "," << dataset.get_time(static_cast<int>(i));
        for (const Sample& sample : dataset.get_samples())
        {
            if (i < sample.size())
            {
                const cv::Point2f coordinate = sample.get_coordinate(static_cast<int>(i));
                file << "," << coordinate.x << "," << coordinate.y;
            }
        }
        file << "\n";
    }

    file.close();
    return true;
}




Dataset DatasetIO::import_csv(const std::string& file_path)
{
    
    std::ifstream file(file_path);
    if(!file.is_open())
    {
        std::cerr << "Could not open file!" << std::endl;
        return Dataset();
    }

    Dataset dataset;
    std::string line;
    
    //Read Header
    std::getline(file, line);
    std::vector<std::string> header = split(line, ',');
    if(header[0] != "frame" || header[1] != "time" || header.size() <=2){
        std::cerr << "Invalid header format" << std::endl;
        return Dataset();
    }
    for (size_t i = 2; i < header.size(); i += 2)
    {
        if (i + 1 >= header.size()) //uneven number of entries
        {
            std::cerr << "Uneven sample dimensions" << std::endl;
            return Dataset();
        }
        const std::string x_column = header[i];
        const std::string y_column = header[i + 1];
        if(!(x_column.size() >= 2 && x_column[x_column.size() - 2] == '_' && (x_column[x_column.size() - 1] == 'x' || x_column[x_column.size() - 1] == 'X')
        && y_column.size() >= 2 && y_column[y_column.size() - 2] == '_' && (y_column[y_column.size() - 1] == 'y' || y_column[y_column.size() - 1] == 'Y')))
        {
            return Dataset();
        }
        const std::string sample_id = x_column.substr(0, x_column.size() - 2);
        if (y_column != sample_id + "_y")
        {
            return Dataset();
        }
        dataset.add_sample(sample_id);
    }

    //Read Content
    while(std::getline(file, line))
    {
        std::vector<std::string> row = split(line, ',');
        if(row.size() != header.size()){
            std::cerr << "Row has not the same dimension as header!" << std::endl;
            return Dataset();
        }

        //Load Frame + Time 
        int frame;
        double time;
        try {
            frame = std::stoi(row[0]);
            time = std::stod(row[1]);            
        }catch(const std::invalid_argument&){
            std::cerr << "Frame or time not valid" << std::endl;
            return Dataset();
        }
        dataset.add_time(frame, time);

        //Load samples
        const std::vector<Sample>& samples = dataset.get_samples();
        for (std::size_t i = 0; i < samples.size(); i++)
        {
            const int x_index = 2 + static_cast<int>(i) * 2;
            const int y_index = x_index + 1;

            float x = std::numeric_limits<float>::quiet_NaN();
            float y = std::numeric_limits<float>::quiet_NaN();
            if (!(row[x_index].empty() || row[y_index].empty()))
            {
                x = std::stof(row[x_index]);
                y = std::stof(row[y_index]);         
            }
            dataset.add_coordinate(samples[i].get_id(), frame, cv::Point2f(x, y));
        }
    }
    file.close();
    return dataset;
}




std::vector<std::string> DatasetIO::split(const std::string& str, char delimiter)
{
    std::vector<std::string> result;
    result.reserve(1 + std::count(str.begin(), str.end(), delimiter));

    std::size_t start = 0;
    std::size_t pos;
    
    while ((pos = str.find(delimiter, start)) != std::string::npos)
    {
        result.emplace_back(str, start, pos - start);
        start = pos + 1;
    }

    result.emplace_back(str, start);
    return result;
}





