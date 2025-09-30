#pragma once

#include <ea_data_structures/ea_data_structures.h>
#include <atomic>

/*
* A lock free buffer meant to share big objects between threads
*
* The idea is push() can be called from any thread, but pull() provides a safe
* pointer to use from a specific thread that remains untouched
* until it's next pull() call.
*
* This buffer is meant for cases where we want the RealTime thread to know when it should pull.
* Whenever it wants, it can pull the latest pushed changes using the futureReadPos variable

* Set `size` to a couple of numThreads multiples that are pushing

*/
template <typename T, int size = 5>
class SingleReaderBuffer
{
public:
    void push(const T& object)
    {
        auto pos = writePos.load();
        incrementWriteLocation(pos);

        // Copying....
        array[pos] = object;

        /* After writing the object, the position is saved for future realtime reads */
        futureReadPos.store(pos);
    }

    T& pull()
    {
        /* This allows the processor to be able to stick to a particular snapshot of the data
        without any other thread distorting its data.

        It can pull the data at its own pace.

        No calls to pull() = the processor's reading data will be intact
        a single call to pull() = guaranteed latest data position that has been pushed by the GUI */

        auto readPos = futureReadPos.load();
        currentReadPosition.store(readPos);
        return array[readPos];
    }

private:

    // To push GUI data, this sets a new position other than the one RealTime is using
    void incrementWriteLocation(int prevLocation)
    {
        do
        {
            prevLocation++;

            if (prevLocation >= size)
                prevLocation = 0;

        } while (prevLocation == currentReadPosition.load());

        writePos.store(prevLocation);
    }

    // Position where GUI thread can write the data to
    std::atomic<int> writePos{ 1 };

    // Position where RealTime thread is currently reading the data at
    std::atomic<int> currentReadPosition{ 0 };

    // Position where the RealTime thread should be using in the future
    std::atomic<int> futureReadPos{ 0 };

    EA::Array<T, size> array;
};

template <typename T, int numReaders = 5>
class MultipleReaderSingleWriterBuffer 
{
public:
    void push()
    {
        auto pos = writePos.load();
        incrementWriteLocation(pos);

        futureReadPos.store(pos);
    }

    T& pull(int readerThreadID)
    {
        auto readPos = futureReadPos.load();
        currentReadPosition[readerThreadID].store(readPos);

        return array[readPos];
    }

    T& getWriteData()
    {
        return array[writePos.load()];
    }

private:

    void incrementWriteLocation(int prevLocation)
    {
        do
        {
            prevLocation++;

            if (prevLocation >= size)
                prevLocation = 0;

        } while (doesAnyThreadReadsAt(prevLocation));

        writePos.store(prevLocation);
    }

    bool doesAnyThreadReadsAt(int pos)
    {
        for (auto& readPos : currentReadPosition)
        {
            if (pos == readPos.load())
                return true;
        }

        return false;
    }

    // Position where writer thread is writing
    std::atomic<int> writePos{ 1 };

    // Position where each reader thread is currently reading the data at
    std::array<std::atomic<int>, numReaders> currentReadPosition{ 0 };

    // Position where the reader threads should be reading from in the future
    std::atomic<int> futureReadPos{ 0 };

    int static constexpr size = numReaders + 1 /* writer */ + 2 /* extra */;

    EA::Array<T, size> array;
};
