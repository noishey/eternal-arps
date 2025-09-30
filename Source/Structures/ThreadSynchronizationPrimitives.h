#pragma once

#include "RingBuffers.h"

/* SINGLE READER SINGLE WRITER 
 * 
 * Two threads work on the same type data - One reads and one writes
 * After the writer thread pushes with pushFromWriter(),
 * the reader thread can access it using pullForReader()
 * 
 * This is a useful object for classic cases of sharing random data
 * that gets edited in the GUI but read from the processor
 *
 * 
 *  
*/

namespace PI
{

template <typename T, int fifoSize = 5>
class SingleReaderSingleWriter
{
public:
    SingleReaderSingleWriter() 
    {
        pushFromWriter();
        pullForReader();
    }

    //Reader should check this once in a while and should call pullForReader() if true
    std::atomic<bool> shouldReaderPull;

    //Returns writer thread's version of the object
    T& getForWriter() 
    {
        return data; 
    }

    //Returns reader thread's version of the object
    T* getForReader() 
    {
        return rt; 
    }

    //Call this from the GUI thread to push the data from GUI to RealTime thread
    void pushFromWriter()
    {
        fifo.push(data);
        shouldReaderPull.store(true);
    }

    // Returns the RealTime thread's version of the object. Call this from RealTime thread.Only valid during processBlock.
    T* pullForReader()
    {
        rt = &fifo.pull();
        shouldReaderPull.store(false);
        return rt;
    }

private:

    // Writer thread works on this data
    T data;

    //Reader thread works on this data
    T* rt = nullptr;
    SingleReaderBuffer<T, fifoSize> fifo;
};

/* MULTIPLE READER SINGLE WRITER
 *
 * Two thread can read and one can write the same type data
 * 
 * After the writer thread pushes with pushFromWriter(),
 * the reader thread can access it using pullForReader(its ID)
 *
 * This is a useful object for classic cases of sharing random data
 * that gets generated in a thread but accessed in both GUI and processor
 *
 *
 *
*/

template <typename T, int numReaders = 5>
class MultipleReaderSingleWriter
{
public:
    MultipleReaderSingleWriter() 
        : shouldReadersPull { false }
        , readersData       { nullptr }
    { 
        buffer.push();
        getForWriter();

        for (int i = 0; i < readersData.size(); ++i)
            pullForReader(i);
    }

    //Check this once in a while to check if the reader should call pullForReader()
    std::atomic<bool> const& shouldPull(int readerThreadID)
    {
        return shouldReadersPull[readerThreadID];
    }

    //Returns writer thread's version of the object
    T* getForWriter() { return &buffer.getWriteData(); }

    //Returns reader thread's version of the object
    T* getForReader(int readerThreadID) { return readersData[readerThreadID]; }

    void pushFromWriter()
    {
        buffer.push();

        for(auto& elem : shouldReadersPull)
            elem.store(true);
    }

    T* pullForReader(int readerThreadID)
    {
        readersData[readerThreadID] = &buffer.pull(readerThreadID);
        shouldReadersPull[readerThreadID].store(false);
        return readersData[readerThreadID];
    }

private:

    std::array<std::atomic<bool>, numReaders> shouldReadersPull;

    std::array<T*, numReaders> readersData;
    MultipleReaderSingleWriterBuffer<T, numReaders> buffer;
};

} // namespace PI