#ifndef SEM3_IDICTIONARY_H
#define SEM3_IDICTIONARY_H
#include <cstddef>
#include "ArraySequence.h"
template <typename Key, typename Value>
class IDictionary {
public:
    virtual ~IDictionary() = default;
    virtual std::size_t GetCount() const = 0;
    virtual std::size_t GetCapacity() const = 0;
    virtual Value& Get(const Key& key) = 0;
    virtual const Value& Get(const Key& key) const = 0;
    virtual bool ContainsKey(const Key& key) const = 0;
    virtual void Add(Key& key, Value& value) = 0;
    virtual void Remove(Key& key) = 0;
    virtual ArraySequence<Key> GetKeys() const = 0;
};


#endif //SEM3_IDICTIONARY_H