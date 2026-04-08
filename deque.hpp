#ifndef SJTU_DEQUE_HPP
#define SJTU_DEQUE_HPP

#include "exceptions.hpp"
#include <cstddef>

namespace sjtu {

template <class T> class deque {
private:
    static const size_t BLOCK_SIZE = 256;
    T** map;
    size_t map_size;
    size_t start_map_idx;
    size_t start_idx;
    size_t end_map_idx;
    size_t end_idx;
    size_t sz;

    void reallocate_map() {
        size_t num_blocks_to_copy = (end_map_idx < map_size ? end_map_idx : map_size - 1) - start_map_idx + 1;
        size_t new_map_size = map_size;
        if (num_blocks_to_copy * 2 > map_size) {
            new_map_size = map_size == 0 ? 8 : map_size * 3;
        }
        T** new_map = new T*[new_map_size];
        for (size_t i = 0; i < new_map_size; ++i) new_map[i] = nullptr;
        
        size_t new_start_map_idx = (new_map_size - num_blocks_to_copy) / 2;
        for (size_t i = 0; i < num_blocks_to_copy; ++i) {
            new_map[new_start_map_idx + i] = map[start_map_idx + i];
        }
        
        for (size_t i = 0; i < map_size; ++i) {
            if (i < start_map_idx || i > (end_map_idx < map_size ? end_map_idx : map_size - 1)) {
                if (map[i]) {
                    delete[] reinterpret_cast<char*>(map[i]);
                }
            }
        }
        
        delete[] map;
        
        map = new_map;
        map_size = new_map_size;
        end_map_idx = new_start_map_idx + (end_map_idx - start_map_idx);
        start_map_idx = new_start_map_idx;
    }

public:
    class const_iterator;
    class iterator {
        friend class deque;
        friend class const_iterator;
    private:
        deque* dq;
        size_t offset;
    public:
        iterator(deque* dq = nullptr, size_t offset = 0) : dq(dq), offset(offset) {}
        
        iterator operator+(const int &n) const {
            return iterator(dq, offset + n);
        }
        iterator operator-(const int &n) const {
            return iterator(dq, offset - n);
        }
        int operator-(const iterator &rhs) const {
            if (dq != rhs.dq) throw invalid_iterator();
            return offset - rhs.offset;
        }
        iterator &operator+=(const int &n) {
            offset += n;
            return *this;
        }
        iterator &operator-=(const int &n) {
            offset -= n;
            return *this;
        }
        iterator operator++(int) {
            iterator tmp = *this;
            offset++;
            return tmp;
        }
        iterator &operator++() {
            offset++;
            return *this;
        }
        iterator operator--(int) {
            iterator tmp = *this;
            offset--;
            return tmp;
        }
        iterator &operator--() {
            offset--;
            return *this;
        }
        T &operator*() const {
            if (!dq || offset >= dq->sz) throw invalid_iterator();
            return (*dq)[offset];
        }
        T *operator->() const noexcept {
            return &((*dq)[offset]);
        }
        bool operator==(const iterator &rhs) const {
            return dq == rhs.dq && offset == rhs.offset;
        }
        bool operator==(const const_iterator &rhs) const {
            return dq == rhs.dq && offset == rhs.offset;
        }
        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }
        bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }
    };

    class const_iterator {
        friend class deque;
        friend class iterator;
    private:
        const deque* dq;
        size_t offset;
    public:
        const_iterator(const deque* dq = nullptr, size_t offset = 0) : dq(dq), offset(offset) {}
        const_iterator(const iterator& other) : dq(other.dq), offset(other.offset) {}
        
        const_iterator operator+(const int &n) const {
            return const_iterator(dq, offset + n);
        }
        const_iterator operator-(const int &n) const {
            return const_iterator(dq, offset - n);
        }
        int operator-(const const_iterator &rhs) const {
            if (dq != rhs.dq) throw invalid_iterator();
            return offset - rhs.offset;
        }
        const_iterator &operator+=(const int &n) {
            offset += n;
            return *this;
        }
        const_iterator &operator-=(const int &n) {
            offset -= n;
            return *this;
        }
        const_iterator operator++(int) {
            const_iterator tmp = *this;
            offset++;
            return tmp;
        }
        const_iterator &operator++() {
            offset++;
            return *this;
        }
        const_iterator operator--(int) {
            const_iterator tmp = *this;
            offset--;
            return tmp;
        }
        const_iterator &operator--() {
            offset--;
            return *this;
        }
        const T &operator*() const {
            if (!dq || offset >= dq->sz) throw invalid_iterator();
            return (*dq)[offset];
        }
        const T *operator->() const noexcept {
            return &((*dq)[offset]);
        }
        bool operator==(const iterator &rhs) const {
            return dq == rhs.dq && offset == rhs.offset;
        }
        bool operator==(const const_iterator &rhs) const {
            return dq == rhs.dq && offset == rhs.offset;
        }
        bool operator!=(const iterator &rhs) const {
            return !(*this == rhs);
        }
        bool operator!=(const const_iterator &rhs) const {
            return !(*this == rhs);
        }
    };

    deque() : map(nullptr), map_size(8), start_map_idx(4), start_idx(BLOCK_SIZE / 2), end_map_idx(4), end_idx(BLOCK_SIZE / 2), sz(0) {
        map = new T*[map_size];
        for (size_t i = 0; i < map_size; ++i) map[i] = nullptr;
    }
    
    deque(const deque &other) : map(nullptr), map_size(8), start_map_idx(4), start_idx(BLOCK_SIZE / 2), end_map_idx(4), end_idx(BLOCK_SIZE / 2), sz(0) {
        map = new T*[map_size];
        for (size_t i = 0; i < map_size; ++i) map[i] = nullptr;
        for (size_t i = 0; i < other.sz; ++i) {
            push_back(other[i]);
        }
    }

    ~deque() {
        clear();
        for (size_t i = 0; i < map_size; ++i) {
            if (map[i]) {
                delete[] reinterpret_cast<char*>(map[i]);
            }
        }
        delete[] map;
    }

    deque &operator=(const deque &other) {
        if (this == &other) return *this;
        clear();
        for (size_t i = 0; i < other.sz; ++i) {
            push_back(other[i]);
        }
        return *this;
    }

    T &at(const size_t &pos) {
        if (pos >= sz) throw index_out_of_bound();
        return (*this)[pos];
    }
    const T &at(const size_t &pos) const {
        if (pos >= sz) throw index_out_of_bound();
        return (*this)[pos];
    }
    T &operator[](const size_t &pos) {
        if (pos >= sz) throw index_out_of_bound();
        size_t offset = start_idx + pos;
        size_t map_idx = start_map_idx + offset / BLOCK_SIZE;
        size_t idx = offset % BLOCK_SIZE;
        return map[map_idx][idx];
    }
    const T &operator[](const size_t &pos) const {
        if (pos >= sz) throw index_out_of_bound();
        size_t offset = start_idx + pos;
        size_t map_idx = start_map_idx + offset / BLOCK_SIZE;
        size_t idx = offset % BLOCK_SIZE;
        return map[map_idx][idx];
    }

    const T &front() const {
        if (sz == 0) throw container_is_empty();
        return (*this)[0];
    }
    const T &back() const {
        if (sz == 0) throw container_is_empty();
        return (*this)[sz - 1];
    }

    iterator begin() { return iterator(this, 0); }
    const_iterator cbegin() const { return const_iterator(this, 0); }
    iterator end() { return iterator(this, sz); }
    const_iterator cend() const { return const_iterator(this, sz); }

    bool empty() const { return sz == 0; }
    size_t size() const { return sz; }

    void clear() {
        while (!empty()) {
            pop_back();
        }
    }

    iterator insert(iterator pos, const T &value) {
        if (pos.dq != this) throw invalid_iterator();
        size_t offset = pos.offset;
        if (offset == 0) {
            push_front(value);
            return begin();
        }
        if (offset == sz) {
            push_back(value);
            return end() - 1;
        }
        if (offset < sz / 2) {
            push_front(front());
            for (size_t i = 0; i < offset; ++i) {
                (*this)[i] = (*this)[i + 1];
            }
            (*this)[offset] = value;
            return begin() + offset;
        } else {
            push_back(back());
            for (size_t i = sz - 1; i > offset; --i) {
                (*this)[i] = (*this)[i - 1];
            }
            (*this)[offset] = value;
            return begin() + offset;
        }
    }

    iterator erase(iterator pos) {
        if (pos.dq != this || pos.offset >= sz) throw invalid_iterator();
        size_t offset = pos.offset;
        if (offset == 0) {
            pop_front();
            return begin();
        }
        if (offset == sz - 1) {
            pop_back();
            return end();
        }
        if (offset < sz / 2) {
            for (size_t i = offset; i > 0; --i) {
                (*this)[i] = (*this)[i - 1];
            }
            pop_front();
            return begin() + offset;
        } else {
            for (size_t i = offset; i < sz - 1; ++i) {
                (*this)[i] = (*this)[i + 1];
            }
            pop_back();
            return begin() + offset;
        }
    }

    void push_back(const T &value) {
        if (end_map_idx == map_size) {
            reallocate_map();
        }
        if (map[end_map_idx] == nullptr) {
            map[end_map_idx] = reinterpret_cast<T*>(new char[BLOCK_SIZE * sizeof(T)]);
        }
        new (map[end_map_idx] + end_idx) T(value);
        end_idx++;
        if (end_idx == BLOCK_SIZE) {
            end_map_idx++;
            end_idx = 0;
        }
        sz++;
    }

    void pop_back() {
        if (sz == 0) throw container_is_empty();
        if (end_idx == 0) {
            end_map_idx--;
            end_idx = BLOCK_SIZE;
            if (end_map_idx + 1 < map_size && map[end_map_idx + 1]) {
                delete[] reinterpret_cast<char*>(map[end_map_idx + 1]);
                map[end_map_idx + 1] = nullptr;
            }
        }
        end_idx--;
        map[end_map_idx][end_idx].~T();
        sz--;
    }

    void push_front(const T &value) {
        if (start_idx == 0) {
            if (start_map_idx == 0) {
                reallocate_map();
            }
            start_map_idx--;
            start_idx = BLOCK_SIZE;
        }
        start_idx--;
        if (map[start_map_idx] == nullptr) {
            map[start_map_idx] = reinterpret_cast<T*>(new char[BLOCK_SIZE * sizeof(T)]);
        }
        new (map[start_map_idx] + start_idx) T(value);
        sz++;
    }

    void pop_front() {
        if (sz == 0) throw container_is_empty();
        map[start_map_idx][start_idx].~T();
        start_idx++;
        if (start_idx == BLOCK_SIZE) {
            if (map[start_map_idx]) {
                delete[] reinterpret_cast<char*>(map[start_map_idx]);
                map[start_map_idx] = nullptr;
            }
            start_map_idx++;
            start_idx = 0;
        }
        sz--;
    }
};

} // namespace sjtu

#endif