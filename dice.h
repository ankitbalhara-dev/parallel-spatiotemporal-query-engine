#ifndef DICE_H
#define DICE_H

#include <vector>
#include <iostream>
#include <thread>
#include <algorithm>
#include <functional>
#include "dataset.h"

using namespace std;


// Dice Query Structure

struct DiceQuery
{
    //Latitude
    bool useLatitude = false;
    bool latitudeRange = false;

    float latitude;
    float minLatitude;
    float maxLatitude;

    // Longitude 
    bool useLongitude = false;
    bool longitudeRange = false;

    float longitude;
    float minLongitude;
    float maxLongitude;

    // Time
    bool useTime = false;
    bool timeRange = false;

    Time time;
    Time startTime;
    Time endTime;

    // Custom Time Filters 
    bool customFilter=false;
    bool useDay = false;
    bool useMonth = false;
    bool useYear = false;
    bool useHour = false;

    int day;
    int month;
    int year;
    int hour;
};


// Convert Time into Comparable Number

inline long long timeValue(const Time &t)
{
    return ((long long)t.year * 1000000LL) +
           ((long long)t.month * 10000LL) +
           ((long long)t.day * 100LL) +
           t.hour;
}


// Worker Thread Function

inline void diceThread(const vector<Record> &cube,
                       const DiceQuery &query,
                       int start,
                       int end,
                       vector<Record> &localResult)
{
    for(int i = start; i < end; i++)
    {
        const Record &r = cube[i];

        bool match = true;

        // Latitude
        if(query.useLatitude)
        {
            if(query.latitudeRange)
            {
                match &= (r.latitude >= query.minLatitude &&
                          r.latitude <= query.maxLatitude);
            }
            else
            {
                match &= (r.latitude == query.latitude);
            }
        }
        if(!match)
        continue;

        // Longitude 
        if(query.useLongitude)
        {
            if(query.longitudeRange)
            {
                match &= (r.longitude >= query.minLongitude &&
                          r.longitude <= query.maxLongitude);
            }
            else
            {
                match &= (r.longitude == query.longitude);
            }
        }
        if(!match)
        continue;

                //Exact Time / Time Range
        if(query.useTime)
        {
            long long current = timeValue(r.time);

            if(query.timeRange)
            {
                match &= (current >= timeValue(query.startTime) &&
                          current <= timeValue(query.endTime));
            }
            else
            {
                match &= (current == timeValue(query.time));
            }
        }
        if(!match)
        continue;

        //Custom Time Filters 
        if(query.customFilter){
        if(query.useDay)
            match &= (r.time.day == query.day);

        if(query.useMonth)
            match &= (r.time.month == query.month);

        if(query.useYear)
            match &= (r.time.year == query.year);

        if(query.useHour)
            match &= (r.time.hour == query.hour);

        }
        //Store in Local Buffer
        if(match)
        {
            localResult.push_back(r);
        }
    }
}


// Parallel Dice (Static Partitioning)

inline vector<Record> parallelDice(const vector<Record> &cube,
                                   const DiceQuery &query)
{
    unsigned int numThreads = std::thread::hardware_concurrency();

    if(numThreads == 0)
        numThreads = 4;

    cout << "\nUsing " << numThreads << " Threads\n";

    int totalRecords = cube.size();

    // Ceiling Division
    int chunkSize = (totalRecords + numThreads - 1) / numThreads;

    vector<std::thread> threads;
    // One local buffer per thread
    vector<vector<Record>> localResults(numThreads);

    for(unsigned int i = 0; i < numThreads; i++)
    {
        int start = i * chunkSize;
        int end = min(start + chunkSize, totalRecords);

        if(start >= totalRecords)
            break;

        threads.emplace_back(
            diceThread,
            cref(cube),
            cref(query),
            start,
            end,
            ref(localResults[i])
        );
    }

    //Wait for all threads 
    for(std::thread &t : threads)
    {
        t.join();
    }

    //Merge Local Buffers 
    vector<Record> result;

    for(unsigned int i = 0; i < localResults.size(); i++)
    {
        result.insert(result.end(),
                      localResults[i].begin(),
                      localResults[i].end());
    }

    return result;
}


// Print Cube

inline void printCube(const vector<Record> &cube)
{
    for(const Record &r : cube)
    {
        cout << "Latitude : " << r.latitude
             << "  Longitude : " << r.longitude
             << "  Date : "
             << r.time.day << "-"
             << r.time.month << "-"
             << r.time.year
             << "  Hour : " << r.time.hour
             << "  Precipitation : "
             << r.precipitation << " mm"
             << endl;
    }
}

#endif