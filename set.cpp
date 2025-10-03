#include <iostream>
#include <forward_list>
#include <vector>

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

template <typename Key>
class UnorderedSet {
private:
    std::vector<std::forward_list<Key>> buckets;
    size_t elem_count {0};
    size_t bucket_count {7};
    double load_factor {0};
    double const_load_factor {1};
public:
    using key_type = Key;
    using value_type = Key;
    using size_type = std::size_t;
    using difference_type =	std::ptrdiff_t;
    using reference = value_type&;
    using const_reference = const value_type&;

    UnorderedSet(size_t bucket_c = 7, double load = 1) : buckets(bucket_c), bucket_count(bucket_c), const_load_factor(load) { }
    ~UnorderedSet() = default;

    void insert(const Key& key) {
        if (find(key)) return;
        int ind = std::hash<Key>{}(key) % bucket_count;
        buckets[ind].push_front(key);
        ++elem_count;
        load_factor = elem_count * 1.0 / bucket_count;
        if (load_factor >= const_load_factor) rehash();
    }

    void insert(Key&& key) {
        if (find(key)) return;
        int ind = std::hash<Key>{}(key) % bucket_count;
        buckets[ind].push_front(std::move(key));
        ++elem_count;
        load_factor = elem_count * 1.0 / bucket_count;
        if (load_factor >= const_load_factor) rehash();
    }

    bool find(const Key& key) {
        int ind = std::hash<Key>{}(key) % bucket_count;
        for (const auto& it : buckets[ind]) {
            if (it == key) return true;
        }
        return false;
    }

    void erase(const Key& key) {
        if (!find(key)) return;
        int ind = std::hash<Key>{}(key) % bucket_count;
        for (auto it = buckets[ind].before_begin(); std::next(it) != buckets[ind].end(); ++it) {
            if (*std::next(it) == key) {
                buckets[ind].erase_after(it);
                --elem_count;
                load_factor = elem_count * 1.0 / bucket_count;
                return;
            }
        }
    }

    void rehash() {
        size_t nsize = nextPrime(bucket_count * 2);
        std::vector <std::forward_list<Key>> nbuckets (nsize);
        for (auto& b : buckets) {
            for (auto& elem : b) {
                size_t ind = std::hash<Key>{}(elem) % nsize;
                nbuckets[ind].push_front(elem);
            }
        }
        buckets.swap(nbuckets);
        bucket_count = nsize;
        load_factor = elem_count * 1.0 / bucket_count;
    }
};

#include <iostream>
#include <string>

int main() {
    UnorderedSet<int> s;
    int x = 10;
    s.insert(x);
    s.insert(20);
    s.insert(30);
    s.insert(40);
    std::cout << "Find 10: " << s.find(10) << std::endl;
    std::cout << "Find 20: " << s.find(20) << std::endl;
    std::cout << "Find 99: " << s.find(99) << std::endl;
    s.erase(20);
    std::cout << "Find 20 after erase: " << s.find(20) << std::endl;
    s.erase(99);

    for (int i = 100; i < 115; ++i) {
        s.insert(i);
    }
    std::cout << "Find 110 after rehash: " << s.find(110) << std::endl;

    return 0;
}