#pragma once
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace bus {

// CircularLinkedList: luu lo trinh cac tram khep kin cua mot tuyen xe buyt.
// Chon cau truc nay vi xe chay vong tron (tram cuoi noi truc tiep ve tram dau).
// Do phuc tap: pushBack O(1), at(i) O(n), indexOf O(n), toVector O(n), bo nho O(n).
template <typename T>
class CircularLinkedList {
    struct Node { T value; Node* next; explicit Node(const T& v) : value(v), next(nullptr) {} };
    Node* head_ = nullptr;
    Node* tail_ = nullptr;
    std::size_t size_ = 0;
public:
    CircularLinkedList() = default;
    ~CircularLinkedList() { clear(); }
    CircularLinkedList(const CircularLinkedList& other) { for (const auto& v : other.toVector()) pushBack(v); }
    CircularLinkedList& operator=(const CircularLinkedList& other) {
        if (this != &other) { clear(); for (const auto& v : other.toVector()) pushBack(v); }
        return *this;
    }
    CircularLinkedList(CircularLinkedList&& other) noexcept : head_(other.head_), tail_(other.tail_), size_(other.size_) { other.head_ = nullptr; other.tail_ = nullptr; other.size_ = 0; }
    CircularLinkedList& operator=(CircularLinkedList&& other) noexcept {
        if (this != &other) { clear(); head_ = other.head_; tail_ = other.tail_; size_ = other.size_; other.head_ = nullptr; other.tail_ = nullptr; other.size_ = 0; }
        return *this;
    }
    void clear() noexcept {
        if (!head_) return;
        Node* cur = head_->next;
        while (cur != head_) { Node* next = cur->next; delete cur; cur = next; }
        delete head_; head_ = nullptr; tail_ = nullptr; size_ = 0;
    }
    void pushBack(const T& value) {
        Node* node = new Node(value);
        if (!head_) { head_ = tail_ = node; node->next = node; }
        else { tail_->next = node; node->next = head_; tail_ = node; }
        ++size_;
    }
    std::size_t size() const noexcept { return size_; }
    bool empty() const noexcept { return size_ == 0; }
    const T& at(std::size_t index) const {
        if (index >= size_) throw std::out_of_range("CircularLinkedList index out of range");
        Node* cur = head_; for (std::size_t i = 0; i < index; ++i) cur = cur->next; return cur->value;
    }
    T& at(std::size_t index) {
        if (index >= size_) throw std::out_of_range("CircularLinkedList index out of range");
        Node* cur = head_; for (std::size_t i = 0; i < index; ++i) cur = cur->next; return cur->value;
    }
    std::vector<T> toVector() const {
        std::vector<T> out; out.reserve(size_); if (!head_) return out;
        Node* cur = head_; do { out.push_back(cur->value); cur = cur->next; } while (cur != head_); return out;
    }
    int indexOf(const std::function<bool(const T&)>& predicate) const {
        if (!head_) return -1;
        Node* cur = head_;
        for (std::size_t i = 0; i < size_; ++i) { if (predicate(cur->value)) return static_cast<int>(i); cur = cur->next; }
        return -1;
    }
};

// LinkedQueue: hang doi FIFO (First-In First-Out) cho che do phuc vu theo thu tu dang ky.
// Do phuc tap: push O(1), pop O(1), empty/size O(1), bo nho O(n).
template <typename T>
class LinkedQueue {
    struct Node { T value; Node* next; explicit Node(const T& v) : value(v), next(nullptr) {} };
    Node* head_ = nullptr; Node* tail_ = nullptr; std::size_t size_ = 0;
public:
    LinkedQueue() = default;
    ~LinkedQueue() { clear(); }
    LinkedQueue(const LinkedQueue&) = delete;
    LinkedQueue& operator=(const LinkedQueue&) = delete;
    void clear() noexcept { while (head_) { Node* n = head_; head_ = head_->next; delete n; } tail_ = nullptr; size_ = 0; }
    void push(const T& value) { Node* n = new Node(value); if (tail_) tail_->next = n; else head_ = n; tail_ = n; ++size_; }
    bool pop(T& out) { if (!head_) return false; Node* n = head_; out = n->value; head_ = n->next; if (!head_) tail_ = nullptr; delete n; --size_; return true; }
    bool empty() const noexcept { return size_ == 0; }
    std::size_t size() const noexcept { return size_; }
    std::vector<T> values() const { std::vector<T> v; for (Node* n = head_; n; n = n->next) v.push_back(n->value); return v; }
};

// BinaryHeap (Priority Queue): hang doi uu tien phuc vu hanh khach theo nhom uu tien
// (Giang vien > SV khuyet tat > SV nam cuoi > SV khac; cung bac thi theo thu tu dang ky).
// Before(a,b) is true when a must be extracted before b.
// Do phuc tap: push O(log n), pop O(log n), top O(1), bo nho O(n).
template <typename T, typename Before>
class BinaryHeap {
    std::vector<T> data_;
    Before before_;
    void siftUp(std::size_t i) { while (i > 0) { std::size_t p = (i - 1) / 2; if (!before_(data_[i], data_[p])) break; std::swap(data_[i], data_[p]); i = p; } }
    void siftDown(std::size_t i) {
        for (;;) { std::size_t l = i * 2 + 1, r = l + 1, best = i;
            if (l < data_.size() && before_(data_[l], data_[best])) best = l;
            if (r < data_.size() && before_(data_[r], data_[best])) best = r;
            if (best == i) break;
            std::swap(data_[i], data_[best]); i = best;
        }
    }
public:
    explicit BinaryHeap(Before before = Before{}) : before_(before) {}
    void push(const T& value) { data_.push_back(value); siftUp(data_.size() - 1); }
    bool pop(T& out) { if (data_.empty()) return false; out = data_.front(); if (data_.size() == 1) { data_.pop_back(); return true; } data_.front() = data_.back(); data_.pop_back(); siftDown(0); return true; }
    const T* top() const { return data_.empty() ? nullptr : &data_.front(); }
    bool empty() const noexcept { return data_.empty(); }
    std::size_t size() const noexcept { return data_.size(); }
};

// ChainedHashMap: bang bam tra cuu nhanh theo ma xe (busId), ma chuyen (tripId), ma tuyen (routeId) va ma hanh khach (personId),
// xu ly va cham bang phuong phap noi ket (Separate Chaining) va tu dong rehash khi he so tai > 0.75.
// Do phuc tap trung binh: put/get/erase/contains O(1); rehash O(n + B); truong hop xau nhat O(n); bo nho O(n + B).
template <typename K, typename V, typename Hash = std::hash<K>>
class ChainedHashMap {
    struct Node { K key; V value; Node* next; Node(const K& k, const V& v, Node* n) : key(k), value(v), next(n) {} };
    static constexpr double kMaxLoadFactor = 0.75;
    std::vector<Node*> buckets_;
    std::size_t size_ = 0;
    Hash hash_{};
    static std::size_t nextPrime(std::size_t n) {
        if (n <= 3) return 3;
        if (n % 2 == 0) ++n;
        for (;; n += 2) {
            bool prime = true;
            for (std::size_t d = 3; d <= n / d; d += 2) {
                if (n % d == 0) { prime = false; break; }
            }
            if (prime) return n;
        }
    }
public:
    explicit ChainedHashMap(std::size_t bucketCount = 101) : buckets_(bucketCount ? bucketCount : 1, nullptr) {}
    ~ChainedHashMap() { clear(); }
    ChainedHashMap(const ChainedHashMap&) = delete;
    ChainedHashMap& operator=(const ChainedHashMap&) = delete;
    ChainedHashMap(ChainedHashMap&& other) noexcept : buckets_(std::move(other.buckets_)), size_(other.size_), hash_(std::move(other.hash_)) { other.size_ = 0; }
    ChainedHashMap& operator=(ChainedHashMap&& other) noexcept {
        if (this != &other) { clear(); buckets_ = std::move(other.buckets_); size_ = other.size_; hash_ = std::move(other.hash_); other.size_ = 0; }
        return *this;
    }
    void clear() noexcept { for (Node*& head : buckets_) { while (head) { Node* n = head; head = head->next; delete n; } } size_ = 0; }
    void rehash(std::size_t newBucketCount) {
        if (newBucketCount < 1) newBucketCount = 1;
        std::vector<Node*> nextBuckets(newBucketCount, nullptr);
        for (Node* head : buckets_) {
            while (head) {
                Node* next = head->next;
                auto idx = hash_(head->key) % newBucketCount;
                head->next = nextBuckets[idx];
                nextBuckets[idx] = head;
                head = next;
            }
        }
        buckets_.swap(nextBuckets);
    }
    bool put(const K& key, const V& value) {
        if (buckets_.empty()) buckets_.assign(1, nullptr);
        auto idx = hash_(key) % buckets_.size();
        for (Node* n = buckets_[idx]; n; n = n->next) if (n->key == key) { n->value = value; return false; }
        if (static_cast<double>(size_ + 1) > static_cast<double>(buckets_.size()) * kMaxLoadFactor) {
            rehash(nextPrime(buckets_.size() * 2 + 1));
            idx = hash_(key) % buckets_.size();
        }
        buckets_[idx] = new Node(key, value, buckets_[idx]); ++size_; return true;
    }
    V* get(const K& key) { if (buckets_.empty()) return nullptr; auto idx = hash_(key) % buckets_.size(); for (Node* n = buckets_[idx]; n; n = n->next) if (n->key == key) return &n->value; return nullptr; }
    const V* get(const K& key) const { if (buckets_.empty()) return nullptr; auto idx = hash_(key) % buckets_.size(); for (Node* n = buckets_[idx]; n; n = n->next) if (n->key == key) return &n->value; return nullptr; }
    bool erase(const K& key) { if (buckets_.empty()) return false; auto idx = hash_(key) % buckets_.size(); Node** p = &buckets_[idx]; while (*p) { if ((*p)->key == key) { Node* n = *p; *p = n->next; delete n; --size_; return true; } p = &((*p)->next); } return false; }
    bool contains(const K& key) const { return get(key) != nullptr; }
    std::size_t size() const noexcept { return size_; }
    std::size_t bucketCount() const noexcept { return buckets_.size(); }
    double loadFactor() const noexcept { return buckets_.empty() ? 0.0 : static_cast<double>(size_) / static_cast<double>(buckets_.size()); }
};

} // namespace bus
