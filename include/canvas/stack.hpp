#pragma once

#include <cstddef>
#include <iterator>
#include <memory>
#include <stdexcept>
#include <utility>

namespace canvas {

// Düğümleri unique_ptr ile zincirlenen yığın (stack) sınıfı.
// Ham delete kullanmıyoruz, bellek RAII ile kendiliğinden temizleniyor.
template <typename T>
class Stack {
private:
    // Node burada önde tanımlanmalı ki const_iterator içinde tip olarak kullanabilelim.
    struct Node {
        T data;
        std::unique_ptr<Node> next;

        template <typename U>
        Node(U&& value, std::unique_ptr<Node> nextNode)
            : data(std::forward<U>(value)), next(std::move(nextNode)) {}
    };

    std::unique_ptr<Node> top_;
    std::size_t size_ = 0;

    // Kopyalarken eleman sırasını (tepeden tabana) bozmamak için kuyruk işaretçisi tutuyoruz.
    void copyFrom(const Stack& other) {
        if (other.empty()) {
            return;
        }
        std::unique_ptr<Node> newTop;
        Node* tail = nullptr;
        for (const Node* cur = other.top_.get(); cur != nullptr; cur = cur->next.get()) {
            auto node = std::make_unique<Node>(cur->data, nullptr);
            Node* raw = node.get(); // std::move'dan önce ham adresi alıyoruz, yoksa boşalır.
            if (newTop == nullptr) {
                newTop = std::move(node);
            } else {
                tail->next = std::move(node);
            }
            tail = raw;
        }
        top_ = std::move(newTop);
        size_ = other.size_;
    }

public:
    // Yığını tepeden tabana (en yeniden en eskiye) sadece okuyarak gezmek için.
    class const_iterator {
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        const_iterator() noexcept = default;
        explicit const_iterator(const Node* node) noexcept : current_(node) {}

        reference operator*() const noexcept { return current_->data; }
        pointer operator->() const noexcept { return &current_->data; }

        const_iterator& operator++() noexcept {
            if (current_ != nullptr) {
                current_ = current_->next.get();
            }
            return *this;
        }

        const_iterator operator++(int) noexcept {
            const_iterator copy = *this;
            ++(*this);
            return copy;
        }

        bool operator==(const const_iterator& other) const noexcept {
            return current_ == other.current_;
        }

        bool operator!=(const const_iterator& other) const noexcept {
            return current_ != other.current_;
        }

    private:
        const Node* current_ = nullptr; // Sahiplik almaz, sadece gözlemci.
    };

    Stack() noexcept = default;

    // Varsayılan yıkıcı özyinelemeli çalışırsa çok büyük yığınlarda taşma yapabiliyor.
    ~Stack() { clear(); }

    Stack(const Stack& other) { copyFrom(other); }

    // Kopyala-ve-değiştir: kendine atama (a = a) ve istisna durumlarında güvenli.
    Stack& operator=(const Stack& other) {
        if (this != &other) {
            Stack tmp(other);
            swap(tmp);
        }
        return *this;
    }

    Stack(Stack&& other) noexcept
        : top_(std::move(other.top_)), size_(other.size_) {
        other.size_ = 0;
    }

    Stack& operator=(Stack&& other) noexcept {
        if (this != &other) {
            clear();
            top_ = std::move(other.top_);
            size_ = other.size_;
            other.size_ = 0;
        }
        return *this;
    }

    void swap(Stack& other) noexcept {
        std::swap(top_, other.top_);
        std::swap(size_, other.size_);
    }

    void push(const T& value) {
        top_ = std::make_unique<Node>(value, std::move(top_));
        ++size_;
    }

    void push(T&& value) {
        top_ = std::make_unique<Node>(std::move(value), std::move(top_));
        ++size_;
    }

    void pop() {
        if (empty()) {
            throw std::underflow_error("Bos yigindan eleman cikarilamaz.");
        }
        top_ = std::move(top_->next);
        --size_;
    }

    T& top() {
        if (empty()) {
            throw std::underflow_error("Bos yiginin tepe elemanina erisilemez.");
        }
        return top_->data;
    }

    const T& top() const {
        if (empty()) {
            throw std::underflow_error("Bos yiginin tepe elemanina erisilemez.");
        }
        return top_->data;
    }

    bool empty() const noexcept { return size_ == 0; }
    std::size_t size() const noexcept { return size_; }

    // Düğümleri döngüyle tek tek bırakır, çağrı yığınını şişirmez.
    void clear() noexcept {
        while (top_ != nullptr) {
            top_ = std::move(top_->next);
        }
        size_ = 0;
    }

    const_iterator begin() const noexcept { return const_iterator(top_.get()); }
    const_iterator end() const noexcept { return const_iterator(nullptr); }
    const_iterator cbegin() const noexcept { return begin(); }
    const_iterator cend() const noexcept { return end(); }
};

} // namespace canvas
