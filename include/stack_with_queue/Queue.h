#ifndef QUEUE_H
#define QUEUE_H

#include <vector>
#include <stdexcept>
#include <utility>
#include <cstddef>

template<typename T>
class Queue {
private:
    std::vector<T> buffer;     // Внутренний динамический массив
    size_t front_index = 0;    // Индекс первого элемента (голова очереди)
    size_t back_index = 0;     // Индекс позиции для вставки
    size_t element_count = 0;  // Текущее количество элементов
    size_t buffer_capacity = 0;// Логическая вместимость буфера

    static constexpr size_t DEFAULT_CAPACITY = 4;

    // Перевыделение памяти с сохранением порядка элементов
    void reallocate(size_t new_capacity) {
        std::vector<T> new_buffer;
        new_buffer.reserve(new_capacity);

        // Копируем элементы последовательно, начиная с front_index
        for (size_t i = 0; i < element_count; ++i) {
            size_t old_index = (front_index + i) % buffer_capacity;
            new_buffer.push_back(std::move_if_noexcept(buffer[old_index]));
        }

        buffer = std::move(new_buffer);
        front_index = 0;
        back_index = element_count;
        buffer_capacity = new_capacity;
    }

    // Проверка необходимости расширения буфера
    void check_capacity() {
        if (element_count == buffer_capacity) {
            size_t new_capacity =
                (buffer_capacity == 0) ? DEFAULT_CAPACITY : buffer_capacity * 2;
            reallocate(new_capacity);
        }
    }

public:
    Queue() {
        buffer.reserve(DEFAULT_CAPACITY);
        buffer_capacity = DEFAULT_CAPACITY;
    }

    explicit Queue(size_t initial_capacity) {
        if (initial_capacity == 0) initial_capacity = 1;
        buffer.reserve(initial_capacity);
        buffer_capacity = initial_capacity;
    }

    // Copy constructor
    Queue(const Queue& other)
        : buffer(other.buffer),
        front_index(other.front_index),
        back_index(other.back_index),
        element_count(other.element_count),
        buffer_capacity(other.buffer_capacity) {
    }

    // Move constructor
    Queue(Queue&& other) noexcept
        : buffer(std::move(other.buffer)),
        front_index(other.front_index),
        back_index(other.back_index),
        element_count(other.element_count),
        buffer_capacity(other.buffer_capacity) {

        // Обнуляем перемещённый объект
        other.front_index = other.back_index =
            other.element_count = other.buffer_capacity = 0;
    }

    Queue& operator=(const Queue& other) {
        if (this != &other) {
            buffer = other.buffer;
            front_index = other.front_index;
            back_index = other.back_index;
            element_count = other.element_count;
            buffer_capacity = other.buffer_capacity;
        }
        return *this;
    }

    Queue& operator=(Queue&& other) noexcept {
        if (this != &other) {
            buffer = std::move(other.buffer);
            front_index = other.front_index;
            back_index = other.back_index;
            element_count = other.element_count;
            buffer_capacity = other.buffer_capacity;

            other.front_index = other.back_index =
                other.element_count = other.buffer_capacity = 0;
        }
        return *this;
    }

    ~Queue() = default;

    // Добавление элемента (lvalue)
    void push(const T& value) {
        check_capacity();

        if (back_index < buffer.size())
            buffer[back_index] = value;
        else
            buffer.push_back(value);

        back_index = (back_index + 1) % buffer_capacity;
        ++element_count;
    }

    // Добавление элемента (rvalue)
    void push(T&& value) {
        check_capacity();

        if (back_index < buffer.size())
            buffer[back_index] = std::move(value);
        else
            buffer.push_back(std::move(value));

        back_index = (back_index + 1) % buffer_capacity;
        ++element_count;
    }

    void pop() {
        if (empty())
            throw std::out_of_range("Queue::pop: queue is empty");

        // Сдвигаем голову (кольцевая логика)
        front_index = (front_index + 1) % buffer_capacity;
        --element_count;
    }

    T& front() {
        if (empty())
            throw std::out_of_range("Queue::front: queue is empty");

        return buffer[front_index];
    }

    const T& front() const {
        if (empty())
            throw std::out_of_range("Queue::front: queue is empty");

        return buffer[front_index];
    }

    T& back() {
        if (empty())
            throw std::out_of_range("Queue::back: queue is empty");

        // Последний элемент вычисляется относительно back_index
        size_t last_index =
            (back_index == 0) ? buffer_capacity - 1 : back_index - 1;

        return buffer[last_index];
    }

    const T& back() const {
        if (empty())
            throw std::out_of_range("Queue::back: queue is empty");

        size_t last_index =
            (back_index == 0) ? buffer_capacity - 1 : back_index - 1;

        return buffer[last_index];
    }

    bool empty() const noexcept {
        return element_count == 0;
    }

    size_t size() const noexcept {
        return element_count;
    }

    size_t capacity() const noexcept {
        return buffer_capacity;
    }

    void clear() noexcept {
        // Логическое очищение без перевыделения памяти
        front_index = back_index = element_count = 0;
    }

    void reserve(size_t new_capacity) {
        if (new_capacity <= buffer_capacity)
            return;

        if (new_capacity < element_count)
            new_capacity = element_count;

        reallocate(new_capacity);
    }
};

#endif
