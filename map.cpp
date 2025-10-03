#include <iostream>
#include <forward_list>

bool isPrime(int n) { 
    if (n <= 1)  return false; 
    if (n <= 3)  return true; 
    if (n % 2 == 0 || n % 3 == 0) return false; 
  
    for (int i = 5; i * i <= n; i = i + 6) 
        if (n % i == 0 || n % (i + 2) == 0) return false; 
  
    return true; 
} 

int nextPrime(int N) {
    if (N <= 1) return 2;
    int prime = N;
    while (true) {
        prime++;
        if (isPrime(prime)) return prime;
    }
    return prime;
}

template <typename Key, typename T>
class UnorderedMap {
private:
    std::vector<std::forward_list<std::pair<const Key, T>>> buckets;
    double load_factor {0};
    double const_load_factor {1};
    size_t elem_count {0};
    size_t bucket_count {7};
public:
    using key_type = Key;
    using mapped_type =	T;
    using value_type = std::pair<const Key, T>;
    using size_type = std::size_t;
    using difference_type =	std::ptrdiff_t;
    using reference = value_type&;
    using const_reference = const value_type&;
    using pointer = value_type*;
    using const_pointer = const value_type*;
   

    UnorderedMap(size_t bucket_c = 7, double load = 1) : buckets(bucket_c), bucket_count(bucket_c), load_factor(load) { }
    ~UnorderedMap() = default;


    void insert(const value_type& key) {
        if (find(key.first)) return;
        size_t ind = std::hash<Key>{}(key.first) % bucket_count;
        buckets[ind].push_front(key);
        ++elem_count;
        load_factor = elem_count * 1.0 / bucket_count;
        if (load_factor >= const_load_factor) rehash();
    }

    void insert(value_type&& key) {
        if (find(key.first)) return;
        size_t ind = std::hash<Key>{}(key.first) % bucket_count;
        buckets[ind].push_front(std::move(key));
        ++elem_count;
        load_factor = elem_count * 1.0 / bucket_count;
        if (load_factor >= const_load_factor) rehash();
    }

    void erase(const Key& key) {
        size_t ind = std::hash<Key>{}(key) % bucket_count;
        for (auto it = buckets[ind].before_begin(); std::next(it) != buckets[ind].end(); ++it) {
            if ((*(std::next(it))).first == key) {
                buckets[ind].erase_after(it);
                --elem_count;
                load_factor = elem_count * 1.0 / bucket_count;
                return;
            }
        }
    }

    T* find(const Key& key) {
        size_t ind = std::hash<Key>{}(key) % bucket_count;
        for (auto& elem : buckets[ind]) {
            if (elem.first == key) {
                return &elem.second;
            }
        }
        return nullptr;
    }

    void rehash() {
        size_t nsize = nextPrime(bucket_count * 2);
        std::vector <std::forward_list<std::pair<const Key, T>>> nbuckets (nsize);
        for (auto& b : buckets) {
            for (auto& elem : b) {
                size_t ind = std::hash<Key>{}(elem.first) % nsize;
                nbuckets[ind].push_front(elem);
            }
        }
        buckets.swap(nbuckets);
        bucket_count = nsize;
        load_factor = elem_count * 1.0 / bucket_count;
    }

    T& operator[](const Key& key) {
        auto ptr = find(key);
        if (ptr) return *ptr;
        insert({key, T{}});
        return *find(key);
    }

    T& operator[](Key&& key) {
        auto ptr = find(key);
        if (ptr) return *ptr;
        insert({key, T{}});
        return *find(key);
    }
};


int main() {
    UnorderedMap<int, std::string> mp;

    mp.insert({1, "one"});
    mp.insert({2, "two"});
    mp[3] = "three";



    mp.erase(1);

    if (mp.find(1) == nullptr) {
        std::cout << "Key 1 erased successfully\n";
    }

    std::cout << "Key 3: " << mp[3] << "\n";

    return 0;
}
