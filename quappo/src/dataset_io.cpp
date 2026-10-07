#include "quappo/dataset_io.hpp"

DatasetIO::DatasetIO()
{
}

bool DatasetIO::export_csv(const Dataset& dataset, const QString& file_path) const
{
    QFileInfo file_info(file_path);
    const QString csv_path = file_info.path() + "/" + file_info.completeBaseName() + ".csv";
    QFile file(csv_path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        return false;
    }
    QTextStream stream(&file);
    stream << "frame,time";
    for (const Sample& sample : dataset.get_samples())
    {
        stream << "," << sample.get_id() << "_x," << sample.get_id() << "_y";
    }
    stream << "\n";
    std::size_t frame_count = 0;
    for (const Sample& sample : dataset.get_samples())
    {
        frame_count = std::max(frame_count, sample.size());
    }
    for (std::size_t frame = 0; frame < frame_count; ++frame)
    {
        stream << frame << "," << dataset.get_time(static_cast<int>(frame));
        for (const Sample& sample : dataset.get_samples())
        {
            if (frame < sample.size())
            {
                const QPointF coordinate = sample.get_coordinate(static_cast<int>(frame));
                stream << "," << coordinate.x() << "," << coordinate.y();
            }
            else
            {
                stream << ",,";
            }
        }
        stream << "\n";
    }
    return true;
}

Dataset DatasetIO::import_csv(const QString& file_path)
{
    QFile file(file_path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        return Dataset();
    }
    QTextStream stream(&file);
    if (stream.atEnd())
    {
        return Dataset();
    }
    const QStringList header = stream.readLine().split(',');
    if (header.size() < 2 || header[0] != "frame" || header[1] != "time")
    {
        return Dataset();
    }
    Dataset dataset;
    for (int i = 2; i < header.size(); i += 2)
    {
        if (i + 1 >= header.size())
        {
            return Dataset();
        }
        const QString x_column = header[i];
        const QString y_column = header[i + 1];
        if (!x_column.endsWith("_x") || !y_column.endsWith("_y"))
        {
            return Dataset();
        }
        const QString sample_id = x_column.left(x_column.size() - 2);
        if (y_column != sample_id + "_y")
        {
            return Dataset();
        }
        dataset.add_sample(sample_id);
    }
    while (!stream.atEnd())
    {
        const QStringList values = stream.readLine().split(',');
        if (values.size() != header.size())
        {
            return Dataset();
        }
        bool frame_ok = false;
        const int frame = values[0].toInt(&frame_ok);
        if (!frame_ok || frame < 0)
        {
            return Dataset();
        }
        bool time_ok = false;
        const double time = values[1].toDouble(&time_ok);
        if (!time_ok)
        {
            return Dataset();
        }
        dataset.add_time(frame, time);
        const std::vector<Sample>& samples = dataset.get_samples();
        for (std::size_t i = 0; i < samples.size(); ++i)
        {
            const int x_index = 2 + static_cast<int>(i) * 2;
            const int y_index = x_index + 1;
            if (values[x_index].isEmpty() || values[y_index].isEmpty())
            {
                continue;
            }
            bool x_ok = false;
            bool y_ok = false;
            const double x = values[x_index].toDouble(&x_ok);
            const double y = values[y_index].toDouble(&y_ok);
            if (!x_ok || !y_ok)
            {
                return Dataset();
            }
            dataset.add_coordinate(samples[i].get_id(), frame, QPointF(x, y));
        }
    }
    return dataset;
}
