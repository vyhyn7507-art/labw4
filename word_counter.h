#ifndef INCLUDED_WORD_COUNTER_H
#define INCLUDED_WORD_COUNTER_H

#include <array>
#include <string>

namespace counts
{

    struct Entry
    {
        std::string word;
        std::size_t count;
    };



    class WordCounter
    {
    public:
        WordCounter();

        ~WordCounter();

        void increment(const std::string& word);
        void decrement(const std::string& word);
        std::size_t get(const std::string& word) const;

        Entry * begin();
        const Entry * begin() const;

        Entry * end();
        const Entry * end() const;
        
        std::size_t size() const;
        
    private:

        /// @brief Resizes the dynamic entries_ array to the specified minimum capacity if needed
        /// @param minimum_capacity the minimum capacity of the dynamic entries_ array
        /// @return true if the capacity was increased, false if it was already sufficient
        bool ensure_capacity(std::size_t minimum_capacity);


        static const std::size_t INITIAL_CAPACITY = 128;

        Entry* find(const std::string& word);
        const Entry* find(const std::string& word) const;

        Entry* entries_;

        std::size_t count_;
        std::size_t capacity_{INITIAL_CAPACITY};
    };
}


#endif // INCLUDED_WORD_COUNTER_H