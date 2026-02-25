#pragma once

template <class T>
class node {
public:
	T data;
	node* next;
	node* prev;

	node(T data) {
		this->data = data;
		this->next = nullptr;
		this->prev = nullptr;
	}
};

template <class T>
class linked_list {
private:
	node<T>* head;
	node<T>* tail;
	int size;

public:
	linked_list() {
		this->head = nullptr;
		this->tail = nullptr;
		this->size = 0;
	}

	void insert_end(T data) {
		node<T>* new_node = new node<T>(data);
		if (this->head == nullptr) {
			this->head = new_node;
			this->tail = new_node;
		}
		else {
			this->tail->next = new_node;
			new_node->prev = this->tail;
			this->tail = new_node;
		}
		this->size++;
	}

	void insert_front(T data) {
		node<T>* new_node = new node<T>(data);
		if (this->head == nullptr) {
			this->head = new_node;
			this->tail = new_node;
		}
		else {
			new_node->next = this->head;
			this->head->prev = new_node;
			this->head = new_node;
		}
		this->size++;
	}

	void insert_at(T data, int index) {
		if (index < 0 || index > this->size) {
			throw "Index out of bounds";
		}
		node<T>* new_node = new node<T>(data);
		if (index == 0) {
			new_node->next = this->head;
			this->head->prev = new_node;
			this->head = new_node;
		}
		else if (index == this->size) {
			this->tail->next = new_node;
			new_node->prev = this->tail;
			this->tail = new_node;
		}
		else {
			node<T>* current = this->head;
			for (int i = 0; i < index - 1; i++) {
				current = current->next;
			}
			new_node->next = current->next;
			new_node->prev = current;
			current->next->prev = new_node;
			current->next = new_node;
		}
		this->size++;
	}

	void remove_at(int index) {
		if (index < 0 || index >= this->size) {
			throw "Index out of bounds";
		}
		if (index == 0) {
			node<T>* temp = this->head;
			this->head = this->head->next;
			this->head->prev = nullptr;
			delete temp;
		}
		else if (index == this->size - 1) {
			node<T>* temp = this->tail;
			this->tail = this->tail->prev;
			this->tail->next = nullptr;
			delete temp;
		}
		else {
			node<T>* current = this->head;
			for (int i = 0; i < index; i++) {
				current = current->next;
			}
			current->prev->next = current->next;
			current->next->prev = current->prev;
			delete current;
		}
		this->size--;
	}

	void remove(T data) {
		node<T>* current = this->head;
		while (current != nullptr) {
			if (current->data == data) {
				if (current == this->head) {
					node<T>* temp = this->head;
					this->head = this->head->next;
					this->head->prev = nullptr;
					delete temp;
				}
				else if (current == this->tail) {
					node<T>* temp = this->tail;
					this->tail = this->tail->prev;
					this->tail->next = nullptr;
					delete temp;
				}
				else {
					current->prev->next = current->next;
					current->next->prev = current->prev;
					delete current;
				}
				this->size--;
				return;
			}
			current = current->next;
		}
	}

	node<T>* search(T data) {
		node<T>* current = this->head;
		while (current != nullptr) {
			if (current->data == data) {
				return current;
			}
			current = current->next;
		}
		return nullptr;
	}

	void print() {
		node<T>* current = this->head;
		while (current != nullptr) {
			cout << current->data << " ";
			current = current->next;
		}
		cout << endl;
	}

	int get_size() {
		return this->size;
	}

};
	
