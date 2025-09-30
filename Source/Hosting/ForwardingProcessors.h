/*
  =============================================================================

    ForwardingProcessors.
    Created: 16 Feb 2024 2:14:13p
    Author:  Pitch Innovation

  =============================================================================
*/

#pragma once

struct ForwardingProcessors : std::array<EA::Audio::ForwardingProcessor,2>
{
    using std::array<EA::Audio::ForwardingProcessor,2>::array;
    
    template <class Lambda>
    void ForEach(Lambda lamb)
    {
        for(auto& proc : *this)
            lamb(proc);
    }
    
    template <class Lambda>
    void ForEachWithIdx(Lambda lamb)
    {
        for (size_t i = 0; i < size(); i++)
            lamb((*this)[i], i);
    }
};
