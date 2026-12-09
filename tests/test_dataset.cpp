
#include <gtest/gtest.h>

#include "quappo/table/dataset.hpp"

#include <cmath>
#include <map>
#include <string>
#include <vector>

namespace
{

const cv::Point2f A(10.0f, 20.0f);
const cv::Point2f B(30.0f, 40.0f);
const cv::Point2f C(50.0f, 60.0f);

} // namespace


// ==================================================
// Construction
// ==================================================

TEST(DatasetTest, DefaultConstruction)
{
    Dataset dataset;

    EXPECT_EQ(dataset.size(), 0u);
    EXPECT_TRUE(dataset.get_id().empty());
    EXPECT_TRUE(dataset.get_samples().empty());
    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetTest, ConstructionWithId)
{
    Dataset dataset("experiment-1");

    EXPECT_EQ(dataset.get_id(), "experiment-1");
    EXPECT_EQ(dataset.size(), 0u);
}

TEST(DatasetTest, ConstructionWithSize)
{
    Dataset dataset(5);

    EXPECT_EQ(dataset.size(), 5u);
    EXPECT_EQ(dataset.get_times().size(), 5u);
    EXPECT_EQ(dataset.get_samples().size(), 5u);
}

TEST(DatasetTest, ConstructionWithIdAndSize)
{
    Dataset dataset("experiment-1", 5);

    EXPECT_EQ(dataset.get_id(), "experiment-1");
    EXPECT_EQ(dataset.size(), 5u);
    EXPECT_EQ(dataset.get_times().size(), 5u);
}

TEST(DatasetTest, SetAndGetId)
{
    Dataset dataset;

    dataset.set_id("experiment-2");

    EXPECT_EQ(dataset.get_id(), "experiment-2");
}


// ==================================================
// Size management
// ==================================================

TEST(DatasetTest, SetSizeCreatesTimeEntries)
{
    Dataset dataset;

    dataset.set_size(5);

    EXPECT_EQ(dataset.get_times().size(), 5u);
    EXPECT_EQ(dataset.size(), 0u);
}

TEST(DatasetTest, SetSizeResizesExistingSamples)
{
    Dataset dataset;

    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.set_size(5);

    ASSERT_NE(dataset.get_sample("A"), nullptr);
    ASSERT_NE(dataset.get_sample("B"), nullptr);

    EXPECT_EQ(dataset.get_sample("A")->size(), 5u);
    EXPECT_EQ(dataset.get_sample("B")->size(), 5u);
}

TEST(DatasetTest, SetSizeCanShrinkSamples)
{
    Dataset dataset;

    dataset.add_sample("A");
    dataset.set_size(10);

    dataset.set_size(3);

    ASSERT_NE(dataset.get_sample("A"), nullptr);
    EXPECT_EQ(dataset.get_sample("A")->size(), 3u);
    EXPECT_EQ(dataset.get_times().size(), 3u);
}

TEST(DatasetTest, SetSizeZero)
{
    Dataset dataset;

    dataset.add_sample("A");
    dataset.set_size(5);

    dataset.set_size(0);

    EXPECT_EQ(dataset.get_times().size(), 0u);
    EXPECT_EQ(dataset.get_sample("A")->size(), 0u);
    EXPECT_EQ(dataset.size(), 1u);
}


// ==================================================
// Sample management
// ==================================================

TEST(DatasetTest, AddSample)
{
    Dataset dataset;

    dataset.add_sample("A");

    EXPECT_EQ(dataset.size(), 1u);
    EXPECT_TRUE(dataset.sample_id_exist("A"));
}

TEST(DatasetTest, AddSampleUsesExistingTimeSize)
{
    Dataset dataset;

    dataset.set_size(5);
    dataset.add_sample("A");

    ASSERT_NE(dataset.get_sample("A"), nullptr);
    EXPECT_EQ(dataset.get_sample("A")->size(), 5u);
}

TEST(DatasetTest, AddSampleAtBeginning)
{
    Dataset dataset;

    dataset.add_sample("B");
    dataset.add_sample("C");
    dataset.add_sample("A", 0);

    const auto ids = dataset.get_sample_ids();

    ASSERT_EQ(ids.size(), 3u);

    EXPECT_EQ(ids[0], "A");
    EXPECT_EQ(ids[1], "B");
    EXPECT_EQ(ids[2], "C");
}

TEST(DatasetTest, AddSampleAtMiddle)
{
    Dataset dataset;

    dataset.add_sample("A");
    dataset.add_sample("C");
    dataset.add_sample("B", 1);

    const auto ids = dataset.get_sample_ids();

    ASSERT_EQ(ids.size(), 3u);

    EXPECT_EQ(ids[0], "A");
    EXPECT_EQ(ids[1], "B");
    EXPECT_EQ(ids[2], "C");
}

TEST(DatasetTest, AddSampleAtEnd)
{
    Dataset dataset;

    dataset.add_sample("A");
    dataset.add_sample("B", 1);

    const auto ids = dataset.get_sample_ids();

    ASSERT_EQ(ids.size(), 2u);

    EXPECT_EQ(ids[0], "A");
    EXPECT_EQ(ids[1], "B");
}

TEST(DatasetTest, AddSampleRejectsInvalidIndex)
{
    Dataset dataset;

    dataset.add_sample("A");

    dataset.add_sample("B", -1);
    dataset.add_sample("C", 2);

    EXPECT_EQ(dataset.size(), 1u);
    EXPECT_FALSE(dataset.sample_id_exist("B"));
    EXPECT_FALSE(dataset.sample_id_exist("C"));
}

TEST(DatasetTest, RemoveSampleById)
{
    Dataset dataset;

    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.remove_sample("A");

    EXPECT_FALSE(dataset.sample_id_exist("A"));
    EXPECT_TRUE(dataset.sample_id_exist("B"));
    EXPECT_EQ(dataset.size(), 1u);
}

TEST(DatasetTest, RemoveSampleByIndex)
{
    Dataset dataset;

    dataset.add_sample("A");
    dataset.add_sample("B");
    dataset.add_sample("C");

    dataset.remove_sample(1);

    const auto ids = dataset.get_sample_ids();

    ASSERT_EQ(ids.size(), 2u);

    EXPECT_EQ(ids[0], "A");
    EXPECT_EQ(ids[1], "C");
}

TEST(DatasetTest, RemoveNonexistentSampleDoesNothing)
{
    Dataset dataset;

    dataset.add_sample("A");

    dataset.remove_sample("missing");

    EXPECT_EQ(dataset.size(), 1u);
    EXPECT_TRUE(dataset.sample_id_exist("A"));
}

TEST(DatasetTest, RemoveSampleRejectsInvalidIndex)
{
    Dataset dataset;

    dataset.add_sample("A");

    dataset.remove_sample(-1);
    dataset.remove_sample(1);

    EXPECT_EQ(dataset.size(), 1u);
}

TEST(DatasetTest, SampleIdExist)
{
    Dataset dataset;

    dataset.add_sample("A");

    EXPECT_TRUE(dataset.sample_id_exist("A"));
    EXPECT_FALSE(dataset.sample_id_exist("B"));
}

TEST(DatasetTest, GetSampleReturnsNullForUnknownId)
{
    Dataset dataset;

    EXPECT_EQ(dataset.get_sample("missing"), nullptr);
}

TEST(DatasetTest, SetSampleIdsReplacesExistingSamples)
{
    Dataset dataset;

    dataset.add_sample("old");

    dataset.set_sample_ids({"A", "B", "C"});

    EXPECT_EQ(dataset.size(), 3u);

    EXPECT_FALSE(dataset.sample_id_exist("old"));
    EXPECT_TRUE(dataset.sample_id_exist("A"));
    EXPECT_TRUE(dataset.sample_id_exist("B"));
    EXPECT_TRUE(dataset.sample_id_exist("C"));
}

TEST(DatasetTest, GetSampleIdsReturnsCorrectOrder)
{
    Dataset dataset;

    dataset.add_sample("C");
    dataset.add_sample("A");
    dataset.add_sample("B");

    const auto ids = dataset.get_sample_ids();

    ASSERT_EQ(ids.size(), 3u);

    EXPECT_EQ(ids[0], "C");
    EXPECT_EQ(ids[1], "A");
    EXPECT_EQ(ids[2], "B");
}


// ==================================================
// Coordinate management
// ==================================================

TEST(DatasetTest, AddAndRetrieveCoordinate)
{
    Dataset dataset;

    dataset.add_coordinate("A", 2, A);

    EXPECT_TRUE(dataset.sample_id_exist("A"));

    const cv::Point2f result =
        dataset.get_coordinate_from_sample("A", 2);

    EXPECT_FLOAT_EQ(result.x, A.x);
    EXPECT_FLOAT_EQ(result.y, A.y);
}

TEST(DatasetTest, AddCoordinateUpdatesExistingSample)
{
    Dataset dataset;

    dataset.add_coordinate("A", 0, A);
    dataset.add_coordinate("A", 1, B);

    EXPECT_EQ(dataset.size(), 1u);

    EXPECT_EQ(
        dataset.get_coordinate_from_sample("A", 0),
        A
    );

    EXPECT_EQ(
        dataset.get_coordinate_from_sample("A", 1),
        B
    );
}

TEST(DatasetTest, AddCoordinateCreatesMissingSample)
{
    Dataset dataset;

    dataset.add_coordinate("new-sample", 0, A);

    ASSERT_NE(dataset.get_sample("new-sample"), nullptr);

    EXPECT_EQ(
        dataset.get_coordinate_from_sample("new-sample", 0),
        A
    );
}

TEST(DatasetTest, AddCoordinatePreservesManualFlag)
{
    Dataset dataset;

    dataset.add_coordinate("A", 0, A, true);
    dataset.add_coordinate("A", 1, B, false);

    Sample* sample = dataset.get_sample("A");

    ASSERT_NE(sample, nullptr);

    EXPECT_TRUE(sample->get_manually_set(0));
    EXPECT_FALSE(sample->get_manually_set(1));
}

TEST(DatasetTest, AddMultipleCoordinates)
{
    Dataset dataset;

    const std::vector<int> frames = {0, 1, 2};
    const std::vector<cv::Point2f> coordinates = {A, B, C};

    dataset.add_coordinates("A", frames, coordinates);

    const auto result =
        dataset.get_coordinates_from_sample("A", frames);

    ASSERT_EQ(result.size(), 3u);

    EXPECT_EQ(result[0], A);
    EXPECT_EQ(result[1], B);
    EXPECT_EQ(result[2], C);
}

TEST(DatasetTest, AddMultipleCoordinatesWithManualFlags)
{
    Dataset dataset;

    const std::vector<int> frames = {0, 1, 2};
    const std::vector<cv::Point2f> coordinates = {A, B, C};
    const std::vector<bool> manual = {true, false, true};

    dataset.add_coordinates("A", frames, coordinates, manual);

    Sample* sample = dataset.get_sample("A");

    ASSERT_NE(sample, nullptr);

    EXPECT_TRUE(sample->get_manually_set(0));
    EXPECT_FALSE(sample->get_manually_set(1));
    EXPECT_TRUE(sample->get_manually_set(2));
}

TEST(DatasetTest, AddCoordinatesUsingMap)
{
    Dataset dataset;

    std::map<std::string, cv::Point2f> coordinates = {
        {"A", A},
        {"B", B}
    };

    dataset.add_coordinate(coordinates, 0);

    EXPECT_EQ(dataset.size(), 2u);

    EXPECT_EQ(dataset.get_coordinate_from_sample("A", 0), A);
    EXPECT_EQ(dataset.get_coordinate_from_sample("B", 0), B);
}

TEST(DatasetTest, AddCoordinatesUsingMapWithManualFlag)
{
    Dataset dataset;

    std::map<std::string, cv::Point2f> coordinates = {
        {"A", A},
        {"B", B}
    };

    dataset.add_coordinate(coordinates, 0, true);

    ASSERT_NE(dataset.get_sample("A"), nullptr);
    ASSERT_NE(dataset.get_sample("B"), nullptr);

    EXPECT_TRUE(dataset.get_sample("A")->get_manually_set(0));
    EXPECT_TRUE(dataset.get_sample("B")->get_manually_set(0));
}

TEST(DatasetTest, GetCoordinatesReturnsAllSamples)
{
    Dataset dataset;

    dataset.add_coordinate("A", 0, A);
    dataset.add_coordinate("B", 0, B);

    const auto result = dataset.get_coordinate(0);

    ASSERT_EQ(result.size(), 2u);

    EXPECT_EQ(result.at("A"), A);
    EXPECT_EQ(result.at("B"), B);
}

TEST(DatasetTest, GetCoordinatesForMultipleFrames)
{
    Dataset dataset;

    dataset.add_coordinates(
        "A",
        {0, 1, 2},
        {A, B, C}
    );

    const auto result = dataset.get_coordinates({0, 2});

    ASSERT_EQ(result.size(), 1u);
    ASSERT_EQ(result.at("A").size(), 2u);

    EXPECT_EQ(result.at("A")[0], A);
    EXPECT_EQ(result.at("A")[1], C);
}

TEST(DatasetTest, GetCoordinatePointsFlattensSamples)
{
    Dataset dataset;

    dataset.add_coordinates("A", {0, 1}, {A, B});
    dataset.add_coordinates("B", {0, 1}, {C, A});

    const auto result = dataset.get_coordinate_points({0, 1});

    ASSERT_EQ(result.size(), 4u);
}

TEST(DatasetTest, GetCoordinateFromUnknownSampleReturnsZero)
{
    Dataset dataset;

    const cv::Point2f result =
        dataset.get_coordinate_from_sample("missing", 0);

    EXPECT_FLOAT_EQ(result.x, 0.0f);
    EXPECT_FLOAT_EQ(result.y, 0.0f);
}

TEST(DatasetTest, GetCoordinatesFromUnknownSampleReturnsEmpty)
{
    Dataset dataset;

    const auto result =
        dataset.get_coordinates_from_sample("missing", {0, 1});

    EXPECT_TRUE(result.empty());
}


// ==================================================
// Time management
// ==================================================

TEST(DatasetTest, AddAndRetrieveTime)
{
    Dataset dataset;

    dataset.add_time(2, 1.25);

    EXPECT_DOUBLE_EQ(dataset.get_time(2), 1.25);
}

TEST(DatasetTest, AddTimeExpandsTimeVector)
{
    Dataset dataset;

    dataset.add_time(5, 2.5);

    EXPECT_EQ(dataset.get_times().size(), 6u);
    EXPECT_DOUBLE_EQ(dataset.get_time(5), 2.5);
}

TEST(DatasetTest, AddTimeOverwritesExistingTime)
{
    Dataset dataset;

    dataset.add_time(0, 1.0);
    dataset.add_time(0, 2.5);

    EXPECT_DOUBLE_EQ(dataset.get_time(0), 2.5);
}

TEST(DatasetTest, NegativeFrameIsIgnoredWhenAddingTime)
{
    Dataset dataset;

    dataset.add_time(-1, 5.0);

    EXPECT_TRUE(dataset.get_times().empty());
}

TEST(DatasetTest, InvalidFrameReturnsZeroTime)
{
    Dataset dataset;

    dataset.add_time(0, 1.5);

    EXPECT_DOUBLE_EQ(dataset.get_time(-1), 0.0);
    EXPECT_DOUBLE_EQ(dataset.get_time(10), 0.0);
}

TEST(DatasetTest, GetTimesReturnsMutableReference)
{
    Dataset dataset;

    dataset.add_time(0, 1.0);

    dataset.get_times()[0] = 3.5;

    EXPECT_DOUBLE_EQ(dataset.get_time(0), 3.5);
}


// ==================================================
// Missing coordinates
// ==================================================

TEST(DatasetTest, EmptyDatasetHasNoMissingCoordinates)
{
    Dataset dataset;

    EXPECT_EQ(dataset.count_missing_coordinates(), 0u);
}

TEST(DatasetTest, SamplesWithoutCoordinatesHaveNoMissingCoordinates)
{
    Dataset dataset;

    dataset.add_sample("A");
    dataset.add_sample("B");

    EXPECT_EQ(dataset.count_missing_coordinates(), 0u);
}

TEST(DatasetTest, MissingCoordinatesAreCounted)
{
    Dataset dataset;

    dataset.add_sample("A");
    dataset.get_sample("A")->set_size(3);

    EXPECT_EQ(dataset.count_missing_coordinates(), 3u);
}

TEST(DatasetTest, MultipleSamplesMissingCoordinatesAreCounted)
{
    Dataset dataset;

    dataset.add_sample("A");
    dataset.add_sample("B");

    dataset.get_sample("A")->set_size(2);
    dataset.get_sample("B")->set_size(3);

    EXPECT_EQ(dataset.count_missing_coordinates(), 5u);
}

TEST(DatasetTest, SetSampleIdsPreservesInitializedFrameCount)
{
    Dataset dataset;

    dataset.set_size(10);
    dataset.set_sample_ids({"A", "B"});

    ASSERT_EQ(dataset.get_samples().size(), 2u);

    // Newly created samples should have the dataset's frame count.
    EXPECT_EQ(dataset.get_sample("A")->size(), 10u);
    EXPECT_EQ(dataset.get_sample("B")->size(), 10u);
}

TEST(DatasetTest, DuplicateSampleIdsAreNotAllowed)
{
    Dataset dataset;

    dataset.add_sample("A");
    dataset.add_sample("A");

    EXPECT_EQ(dataset.get_samples().size(), 1u);
}

TEST(DatasetTest, AddingCoordinateForExistingDuplicateIdDoesNotCreateAmbiguity)
{
    Dataset dataset;

    dataset.add_sample("A");
    dataset.add_sample("A");

    dataset.add_coordinate("A", 0, cv::Point2f(10, 20));

    EXPECT_EQ(dataset.get_sample_ids().size(), 1u);
}
TEST(DatasetTest, SetSampleIdsIgnoresDuplicateInputIds)
{
    Dataset dataset;

    dataset.set_sample_ids({"A", "B", "A", "C", "B"});

    ASSERT_EQ(dataset.get_samples().size(), 3u);

    EXPECT_TRUE(dataset.sample_id_exist("A"));
    EXPECT_TRUE(dataset.sample_id_exist("B"));
    EXPECT_TRUE(dataset.sample_id_exist("C"));
}
TEST(DatasetTest, AddCoordinateAtNegativeFrameThrows)
{
    Dataset dataset;
    dataset.add_sample("A");

    EXPECT_THROW(
        dataset.add_coordinate("A", -1, cv::Point2f(10, 20)),
        std::out_of_range
    );

    EXPECT_EQ(dataset.get_sample("A")->size(), 0u);
}
TEST(DatasetTest, SparseCoordinatesRemainAlignedAcrossSamples)
{
    Dataset dataset;

    dataset.add_coordinate("A", 0, cv::Point2f(10, 20));
    dataset.add_coordinate("A", 4, cv::Point2f(50, 60));

    dataset.add_coordinate("B", 0, cv::Point2f(30, 40));
    dataset.add_coordinate("B", 4, cv::Point2f(70, 80));

    ASSERT_EQ(dataset.get_sample("A")->size(), 5u);
    ASSERT_EQ(dataset.get_sample("B")->size(), 5u);

    for (const std::string& id : {"A", "B"})
    {
        for (int frame = 1; frame < 4; ++frame)
        {
            const auto coordinate =
                dataset.get_coordinate_from_sample(id, frame);

            EXPECT_TRUE(std::isnan(coordinate.x));
            EXPECT_TRUE(std::isnan(coordinate.y));
        }
    }
}
TEST(DatasetTest, MutableSamplesReferenceModifiesDataset)
{
    Dataset dataset;
    dataset.add_sample("A");

    std::vector<Sample>& samples = dataset.get_samples();

    samples.emplace_back("B");

    EXPECT_EQ(dataset.size(), 2u);
    EXPECT_TRUE(dataset.sample_id_exist("B"));
}