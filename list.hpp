#ifndef SJTU_LIST_HPP
#define SJTU_LIST_HPP

#include "exceptions.hpp"
#include "algorithm.hpp"

#include <climits>
#include <cstddef>

namespace sjtu {
/**
 * a data container like std::list
 * allocate random memory addresses for data and they are doubly-linked in a list.
 */
template<typename T>
class list {
protected:
    class node {
    public:
        T *data;
        node *prev;
        node *next;

        // Default constructor for sentinel node
        node() : data(nullptr), prev(nullptr), next(nullptr) {}

        // Constructor with data
        node(const T &value) : data(new T(value)), prev(nullptr), next(nullptr) {}

        // Destructor
        ~node() {
            if (data != nullptr) {
                delete data;
                data = nullptr;
            }
        }
    };

protected:
    node *head;  // sentinel node at the beginning
    node *tail;  // sentinel node at the end
    size_t list_size;

    /**
     * insert node cur before node pos
     * return the inserted node cur
     */
    node *insert(node *pos, node *cur) {
        cur->prev = pos->prev;
        cur->next = pos;
        pos->prev->next = cur;
        pos->prev = cur;
        list_size++;
        return cur;
    }

    /**
     * remove node pos from list (no need to delete the node)
     * return the removed node pos
     */
    node *erase(node *pos) {
        pos->prev->next = pos->next;
        pos->next->prev = pos->prev;
        list_size--;
        return pos;
    }

public:
    class const_iterator;
    class iterator {
    private:
        node *ptr;
        const list *lst;

    public:
        friend class list;
        friend class const_iterator;

        iterator() : ptr(nullptr), lst(nullptr) {}
        iterator(node *p, const list *l) : ptr(p), lst(l) {}

        /**
         * iter++
         */
        iterator operator++(int) {
            iterator tmp = *this;
            ptr = ptr->next;
            return tmp;
        }

        /**
         * ++iter
         */
        iterator & operator++() {
            ptr = ptr->next;
            return *this;
        }

        /**
         * iter--
         */
        iterator operator--(int) {
            iterator tmp = *this;
            ptr = ptr->prev;
            return tmp;
        }

        /**
         * --iter
         */
        iterator & operator--() {
            ptr = ptr->prev;
            return *this;
        }

        /**
         * *it
         * remember to throw if iterator is invalid
         */
        T & operator *() const {
            if (ptr == nullptr || ptr->data == nullptr) {
                throw invalid_iterator();
            }
            return *(ptr->data);
        }

        /**
         * it->field
         * remember to throw if iterator is invalid
         */
        T * operator ->() const {
            if (ptr == nullptr || ptr->data == nullptr) {
                throw invalid_iterator();
            }
            return ptr->data;
        }

        /**
         * a operator to check whether two iterators are same (pointing to the same memory).
         */
        bool operator==(const iterator &rhs) const {
            return ptr == rhs.ptr;
        }

        bool operator==(const const_iterator &rhs) const {
            return ptr == rhs.ptr;
        }

        /**
         * some other operator for iterator.
         */
        bool operator!=(const iterator &rhs) const {
            return ptr != rhs.ptr;
        }

        bool operator!=(const const_iterator &rhs) const {
            return ptr != rhs.ptr;
        }
    };

    /**
     * has same function as iterator, just for a const object.
     * should be able to construct from an iterator.
     */
    class const_iterator {
    private:
        node *ptr;
        const list *lst;

    public:
        friend class list;
        friend class iterator;

        const_iterator() : ptr(nullptr), lst(nullptr) {}
        const_iterator(node *p, const list *l) : ptr(p), lst(l) {}
        const_iterator(const iterator &other) : ptr(other.ptr), lst(other.lst) {}

        const_iterator operator++(int) {
            const_iterator tmp = *this;
            ptr = ptr->next;
            return tmp;
        }

        const_iterator & operator++() {
            ptr = ptr->next;
            return *this;
        }

        const_iterator operator--(int) {
            const_iterator tmp = *this;
            ptr = ptr->prev;
            return tmp;
        }

        const_iterator & operator--() {
            ptr = ptr->prev;
            return *this;
        }

        const T & operator *() const {
            if (ptr == nullptr || ptr->data == nullptr) {
                throw invalid_iterator();
            }
            return *(ptr->data);
        }

        const T * operator ->() const {
            if (ptr == nullptr || ptr->data == nullptr) {
                throw invalid_iterator();
            }
            return ptr->data;
        }

        bool operator==(const iterator &rhs) const {
            return ptr == rhs.ptr;
        }

        bool operator==(const const_iterator &rhs) const {
            return ptr == rhs.ptr;
        }

        bool operator!=(const iterator &rhs) const {
            return ptr != rhs.ptr;
        }

        bool operator!=(const const_iterator &rhs) const {
            return ptr != rhs.ptr;
        }
    };

    /**
     * Constructs
     * Atleast two: default constructor, copy constructor
     */
    list() {
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;
        list_size = 0;
    }

    list(const list &other) {
        head = new node();
        tail = new node();
        head->next = tail;
        tail->prev = head;
        list_size = 0;

        for (node *p = other.head->next; p != other.tail; p = p->next) {
            push_back(*(p->data));
        }
    }

    /**
     * Destructor
     */
    virtual ~list() {
        clear();
        delete head;
        delete tail;
    }

    /**
     * Assignment operator
     */
    list &operator=(const list &other) {
        if (this == &other) {
            return *this;
        }

        clear();

        for (node *p = other.head->next; p != other.tail; p = p->next) {
            push_back(*(p->data));
        }

        return *this;
    }

    /**
     * access the first / last element
     * throw container_is_empty when the container is empty.
     */
    const T & front() const {
        if (list_size == 0) {
            throw container_is_empty();
        }
        return *(head->next->data);
    }

    const T & back() const {
        if (list_size == 0) {
            throw container_is_empty();
        }
        return *(tail->prev->data);
    }

    /**
     * returns an iterator to the beginning.
     */
    iterator begin() {
        return iterator(head->next, this);
    }

    const_iterator cbegin() const {
        return const_iterator(head->next, this);
    }

    /**
     * returns an iterator to the end.
     */
    iterator end() {
        return iterator(tail, this);
    }

    const_iterator cend() const {
        return const_iterator(tail, this);
    }

    /**
     * checks whether the container is empty.
     */
    virtual bool empty() const {
        return list_size == 0;
    }

    /**
     * returns the number of elements
     */
    virtual size_t size() const {
        return list_size;
    }

    /**
     * clears the contents
     */
    virtual void clear() {
        while (head->next != tail) {
            node *tmp = head->next;
            erase(tmp);
            delete tmp;
        }
    }

    /**
     * insert value before pos (pos may be the end() iterator)
     * return an iterator pointing to the inserted value
     * throw if the iterator is invalid
     */
    virtual iterator insert(iterator pos, const T &value) {
        if (pos.lst != this) {
            throw invalid_iterator();
        }
        node *new_node = new node(value);
        insert(pos.ptr, new_node);
        return iterator(new_node, this);
    }

    /**
     * remove the element at pos (the end() iterator is invalid)
     * returns an iterator pointing to the following element, if pos pointing to the last element, end() will be returned.
     * throw if the container is empty, the iterator is invalid
     */
    virtual iterator erase(iterator pos) {
        if (list_size == 0) {
            throw container_is_empty();
        }
        if (pos.lst != this || pos.ptr == tail || pos.ptr == nullptr || pos.ptr->data == nullptr) {
            throw invalid_iterator();
        }

        node *next_node = pos.ptr->next;
        erase(pos.ptr);
        delete pos.ptr;

        return iterator(next_node, this);
    }

    /**
     * adds an element to the end
     */
    void push_back(const T &value) {
        node *new_node = new node(value);
        insert(tail, new_node);
    }

    /**
     * removes the last element
     * throw when the container is empty.
     */
    void pop_back() {
        if (list_size == 0) {
            throw container_is_empty();
        }
        node *tmp = tail->prev;
        erase(tmp);
        delete tmp;
    }

    /**
     * inserts an element to the beginning.
     */
    void push_front(const T &value) {
        node *new_node = new node(value);
        insert(head->next, new_node);
    }

    /**
     * removes the first element.
     * throw when the container is empty.
     */
    void pop_front() {
        if (list_size == 0) {
            throw container_is_empty();
        }
        node *tmp = head->next;
        erase(tmp);
        delete tmp;
    }

    /**
     * sort the values in ascending order with operator< of T
     */
    void sort() {
        if (list_size <= 1) return;

        // Create array of pointers to data (not copies of data)
        T **arr = new T*[list_size];
        node **nodes = new node*[list_size];

        node *p = head->next;
        size_t idx = 0;
        while (p != tail) {
            arr[idx] = p->data;
            nodes[idx] = p;
            idx++;
            p = p->next;
        }

        // Sort the array of pointers using sjtu::sort
        sjtu::sort<T*>(arr, arr + list_size, [](T* const & a, T* const & b) -> bool {
            return *a < *b;
        });

        // Reassign sorted data pointers back to nodes
        for (idx = 0; idx < list_size; idx++) {
            nodes[idx]->data = arr[idx];
        }

        delete[] arr;
        delete[] nodes;
    }

    /**
     * merge two sorted lists into one (both in ascending order)
     * compare with operator< of T
     * container other becomes empty after the operation
     * for equivalent elements in the two lists, the elements from *this shall always precede the elements from other
     * the order of equivalent elements of *this and other does not change.
     * no elements are copied or moved
     */
    void merge(list &other) {
        if (this == &other) return;

        node *p1 = head->next;
        node *p2 = other.head->next;

        while (p1 != tail && p2 != other.tail) {
            if (*(p2->data) < *(p1->data)) {
                // Remove p2 from other
                node *next2 = p2->next;
                p2->prev->next = p2->next;
                p2->next->prev = p2->prev;
                other.list_size--;

                // Insert p2 before p1 in this
                p2->prev = p1->prev;
                p2->next = p1;
                p1->prev->next = p2;
                p1->prev = p2;
                list_size++;

                p2 = next2;
            } else {
                p1 = p1->next;
            }
        }

        // If other still has elements, append them to this
        if (p2 != other.tail) {
            // Connect remaining elements of other to end of this
            node *first_remaining = p2;
            node *last_remaining = other.tail->prev;

            // Remove from other
            other.head->next = other.tail;
            other.tail->prev = other.head;

            // Insert into this before tail
            first_remaining->prev = tail->prev;
            last_remaining->next = tail;
            tail->prev->next = first_remaining;
            tail->prev = last_remaining;

            list_size += other.list_size;
            other.list_size = 0;
        }
    }

    /**
     * reverse the order of the elements
     * no elements are copied or moved
     */
    void reverse() {
        if (list_size <= 1) return;

        node *p = head->next;
        while (p != tail) {
            // Swap prev and next pointers for each node
            node *tmp = p->prev;
            p->prev = p->next;
            p->next = tmp;
            p = p->prev; // Move to next node (which is now in prev due to swap)
        }

        // Swap prev and next for head and tail sentinels
        node *tmp = head->prev;
        head->prev = head->next;
        head->next = tmp;

        tmp = tail->prev;
        tail->prev = tail->next;
        tail->next = tmp;

        // Swap head and tail pointers in the list
        tmp = head;
        head = tail;
        tail = tmp;
    }

    /**
     * remove all consecutive duplicate elements from the container
     * only the first element in each group of equal elements is left
     * use operator== of T to compare the elements.
     */
    void unique() {
        if (list_size <= 1) return;

        node *p = head->next;
        while (p != tail && p->next != tail) {
            if (*(p->data) == *(p->next->data)) {
                node *dup = p->next;
                erase(dup);
                delete dup;
            } else {
                p = p->next;
            }
        }
    }
};

}

#endif //SJTU_LIST_HPP
