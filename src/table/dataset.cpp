std::vector<std::string> Dataset::get_sample_ids() const
{
    std::vector<std::string> sample_ids;
    sample_ids.reserve(samples_.size());
    for (const Sample& sample : samples_)
    {
        sample_ids.push_back(sample.get_id());
    }
    return sample_ids;
}
