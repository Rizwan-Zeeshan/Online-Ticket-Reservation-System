#pragma once
#include "LinkedList.h"

template <class T>
class queue {
private:
	linked_list<T> list;

public:
	queue() {}

	void enqueue(T data) {
		list.insert_end(data);
	}

	T dequeue() {
		T data = list.get_head();
		list.remove_head();
		return data;
	}

	bool is_empty() {
		return list.is_empty();
	}

	int get_size() {
		return list.get_size();
	}

	T front() {
		return list.get_head();
	}

	T rear() {
		return list.get_tail();
	}
};


template <class T>
class priority_node {
public:
	T data;
	int priority;

	priority_node(T data, int priority) {
		this->data = data;
		this->priority = priority;
	}
};

template <class T>
class priority_queue {
private:
	linked_list<priority_node<T>> list;

public:
	priority_queue() {}

	void enqueue(T data, int priority) {
		priority_node<T> new_node(data, priority);
		if (list.is_empty()) {
			list.insert_end(new_node);
		}
		else {
			node<priority_node<T>>* current = list.get_head();
			while (current != nullptr && current->data.priority <= priority) {
				current = current->next;
			}
			if (current == nullptr) {
				list.insert_end(new_node);
			}
			else {
				if (current->prev == nullptr) {
					list.insert_front(new_node);
				}
				else {
					node<priority_node<T>>* new_node = new node<priority_node<T>>(new_node);
					new_node->prev = current->prev;
					new_node->next = current;
					current->prev->next = new_node;
					current->prev = new_node;
				}
			}
		}
	}

	T dequeue() {
		T data = list.get_head().data.data;
		list.remove_head();
		return data;
	}

	bool is_empty() {
		return list.is_empty();
	}

	int get_size() {
		return list.get_size();
	}

	T front() {
		return list.get_head().data.data;
	}

	T rear() {
		return list.get_tail().data.data;
	}
};
