#pragma once
#include "LinkedList.h"

template <class T>
class stack {
private:
	linked_list<T> list;

public:
	stack() {}

	void push(T data) {
		list.insert_front(data);
	}

	T pop() {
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

	T top() {
		return list.get_head();
	}
};