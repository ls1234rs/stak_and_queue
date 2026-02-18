#pragma once

#include <vector>
#include <stdexcept>
#include <utility>

namespace ds {

    // T — тип элементов
    // TContainer — контейнер (по умолчанию std::vector)
    template <typename T, template<typename...> class TContainer = std::vector>
    class Stack {
    public:
        Stack() = default;
        Stack(const Stack&) = default;
        Stack(Stack&&) noexcept = default;   // noexcept важен для оптимизации перемещения
        Stack& operator=(const Stack&) = default;
        Stack& operator=(Stack&&) noexcept = default;
        ~Stack() = default;

        // Универсальный push (поддержка lvalue и rvalue)
        template<typename U>
        void push(U&& value) {
            m_data.push_back(std::forward<U>(value));  // perfect forwarding
        }

        void pop() {
            if (empty()) {
                throw std::out_of_range("Stack::pop: empty stack");  // защита от извлечения из пустого стека
            }
            m_data.pop_back();  // удаляем верхний элемент
        }

        T& top() {
            if (empty()) {
                throw std::out_of_range("Stack::top: empty stack");
            }
            return m_data.back();  // возвращаем ссылку на верхний элемент (LIFO)
        }

        const T& top() const {
            if (empty()) {
                throw std::out_of_range("Stack::top: empty stack");
            }
            return m_data.back();
        }

        bool empty() const noexcept {
            return m_data.empty();
        }

        std::size_t size() const noexcept {
            return m_data.size();
        }

    private:
        TContainer<T> m_data;  // внутренний контейнер хранения
    };

}
