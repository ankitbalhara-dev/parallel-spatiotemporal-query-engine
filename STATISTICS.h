#ifndef STATISTICS_H
#define STATISTICS_H

#include <vector>
#include <thread>
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

#include "dataset.h"

using namespace std;


// Parallel Sum

inline void sumWorker(const vector<Record> &data,
                      int start,
                      int end,
                      double &localSum)
{
    localSum = 0.0;

    for(int i = start; i < end; i++)
        localSum += data[i].precipitation;
}


inline double sum(const vector<Record>& data)
{
    if (data.empty())
        throw runtime_error("Dataset is empty.");

    unsigned int numThreads = thread::hardware_concurrency();

    if (numThreads == 0)
        numThreads = 4;

    if (numThreads > data.size())
        numThreads = static_cast<unsigned int>(data.size());

    vector<thread> threads;
    vector<double> partialSum(numThreads, 0.0);

    size_t blockSize = (data.size() + numThreads - 1) / numThreads;

    size_t start = 0;

    for (unsigned int i = 0; i < numThreads; i++)
    {
        size_t end = min(start + blockSize, data.size());

        threads.emplace_back(sumWorker,
                             cref(data),
                             start,
                             end,
                             ref(partialSum[i]));

        start = end;
    }

    for (thread& t : threads)
        t.join();

    double total = 0.0;

    for (double value : partialSum)
        total += value;

    return total;
}

// Parallel Minimum

inline void minimumWorker(const vector<Record>& data,
                          size_t start,
                          size_t end,
                          double& partialMin)
{
    partialMin = data[start].precipitation;

    for (size_t i = start + 1; i < end; i++)
    {
        if (data[i].precipitation < partialMin)
            partialMin = data[i].precipitation;
    }
}

inline double minimum(const vector<Record>& data)
{
    if (data.empty())
        throw runtime_error("Dataset is empty.");

    unsigned int numThreads = thread::hardware_concurrency();

    if (numThreads == 0)
        numThreads = 4;

    if (numThreads > data.size())
        numThreads = static_cast<unsigned int>(data.size());

    vector<thread> threads;
    vector<double> partialMin(numThreads);

    size_t blockSize = (data.size() + numThreads - 1) / numThreads;

    size_t start = 0;

    for (unsigned int i = 0; i < numThreads; i++)
    {
        size_t end = min(start + blockSize, data.size());

        threads.emplace_back(minimumWorker,
                             cref(data),
                             start,
                             end,
                             ref(partialMin[i]));

        start = end;
    }

    for (thread& t : threads)
        t.join();

    double answer = partialMin[0];

    for (unsigned int i = 1; i < numThreads; i++)
    {
        if (partialMin[i] < answer)
            answer = partialMin[i];
    }

    return answer;
}

// Parallel Maximum

inline void maximumWorker(const vector<Record>& data,
                          size_t start,
                          size_t end,
                          double& partialMax)
{
    partialMax = data[start].precipitation;

    for (size_t i = start + 1; i < end; i++)
    {
        if (data[i].precipitation > partialMax)
            partialMax = data[i].precipitation;
    }
}

inline double maximum(const vector<Record>& data)
{
    if (data.empty())
        throw runtime_error("Dataset is empty.");

    unsigned int numThreads = thread::hardware_concurrency();

    if (numThreads == 0)
        numThreads = 4;

    if (numThreads > data.size())
        numThreads = static_cast<unsigned int>(data.size());

    vector<thread> threads;
    vector<double> partialMax(numThreads);

    size_t blockSize = (data.size() + numThreads - 1) / numThreads;

    size_t start = 0;

    for (unsigned int i = 0; i < numThreads; i++)
    {
        size_t end = min(start + blockSize, data.size());

        threads.emplace_back(maximumWorker,
                             cref(data),
                             start,
                             end,
                             ref(partialMax[i]));

        start = end;
    }

    for (thread& t : threads)
        t.join();

    double answer = partialMax[0];

    for (unsigned int i = 1; i < numThreads; i++)
    {
        if (partialMax[i] > answer)
            answer = partialMax[i];
    }

    return answer;
}

// Mean

inline double mean(const vector<Record> &data)
{
    if (data.empty())
        throw runtime_error("Dataset is empty.");

    return sum(data) / data.size();
}

// Range

inline double range(const vector<Record> &data)
{
    return maximum(data) - minimum(data);
}


// Parallel Variance (Population)

inline void varianceWorker(const vector<Record>& data,
                           double meanValue,
                           size_t start,
                           size_t end,
                           double& partialVariance)
{
    partialVariance = 0.0;

    for (size_t i = start; i < end; i++)
    {
        double diff = data[i].precipitation - meanValue;
        partialVariance += diff * diff;
    }
}

inline double variance(const vector<Record>& data)
{
    if (data.empty())
        throw runtime_error("Dataset is empty.");

    double meanValue = mean(data);

    unsigned int numThreads = thread::hardware_concurrency();

    if (numThreads == 0)
        numThreads = 4;

    if (numThreads > data.size())
        numThreads = static_cast<unsigned int>(data.size());

    vector<thread> threads;
    vector<double> partialVariance(numThreads, 0.0);

    size_t blockSize = (data.size() + numThreads - 1) / numThreads;

    size_t start = 0;

    for (unsigned int i = 0; i < numThreads; i++)
    {
        size_t end = min(start + blockSize, data.size());

        threads.emplace_back(varianceWorker,
                             cref(data),
                             meanValue,
                             start,
                             end,
                             ref(partialVariance[i]));

        start = end;
    }

    for (thread& t : threads)
        t.join();

    double totalVariance = 0.0;

    for (double value : partialVariance)
        totalVariance += value;

    return totalVariance / data.size();
}

// Standard Deviation

inline double standardDeviation(const vector<Record> &data)
{
    return sqrt(variance(data));
}

// Coefficient of Variation.

inline double coefficientOfVariation(const vector<Record> &data)
{
    double avg = mean(data);

    if (avg == 0)
        return 0;

    return (standardDeviation(data) / avg) * 100.0;
}
#endif