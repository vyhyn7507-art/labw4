#include "word_counter.h"


namespace counts
{
    WordCounter::WordCounter():
        entries_{ new Entry[INITIAL_CAPACITY]},
        count_{ 0 },
        capacity_{ INITIAL_CAPACITY }
    {}

    WordCounter::~WordCounter(){
        delete[] entries_;
        entries_ = nullptr;
    }


    bool WordCounter::ensure_capacity(std::size_t minimum_capacity){
        if(capacity_ >= minimum_capacity)return false;
    
        std::size_t new_cap = capacity_ * 2;
        if(new_cap < minimum_capacity)new_cap = minimum_capacity; 
        
        Entry* new_entries = new Entry[new_cap];
        try{
            for(size_t i = 0; i < count_;i++){
                new_entries[i] = std::move(entries_[i]);
            }
        }
        catch(...){
            delete[]new_entries;
            throw;
        }
        delete[]entries_;
        entries_ = new_entries;
        capacity_ = new_cap;
        return true;
    }

    void WordCounter::increment(const std::string& word)
    {
        // if word already in counter, increment its count
        if (auto entry = find(word); entry)
        {
            ++entry->count;
        }
        else
        {
            if (count_ >= capacity_)
            {
                ensure_capacity(capacity_ + 1);
            }
            
            entries_[count_++] = { word, 1 };
        }
    }

    Entry* WordCounter::begin()
    {
        return entries_;
    }

    const Entry* WordCounter::begin() const
    {
        return entries_;
    }


    void WordCounter::decrement(const std::string& word)
    {
        if (auto entry = find(word); entry)
        {
            if (entry->count > 1)
            {
                --entry->count;
            }
        }
    }

    std::size_t WordCounter::get(const std::string& word) const
    {
        if (auto entry = find(word); entry)
        {
            return entry->count;
        }
        return 0;
    }


    Entry* WordCounter::end()
    {
        return begin() + count_;
    }

    const Entry* WordCounter::end() const
    {
        return begin() + count_;
    }
    

    std::size_t WordCounter::size() const
    {
        return count_;
    }
    
    Entry* WordCounter::find(const std::string& word)
    {
        for (std::size_t i = 0; i < count_; ++i)
        {
            if (entries_[i].word == word)
            {
                return &entries_[i];
            }
        }
        return nullptr;
    }
    
    const Entry* WordCounter::find(const std::string& word) const
    {
        for (std::size_t i = 0; i < count_; ++i)
        {
            if (entries_[i].word == word)
            {
                return &entries_[i];
            }
        }
        return nullptr;
    }
}