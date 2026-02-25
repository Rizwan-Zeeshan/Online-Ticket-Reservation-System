#pragma once
#include <iostream>
using namespace std;

template <class T>
class node {
public:
	T data;
	node* left;
	node* right;

	node(T data) {
		this->data = data;
		this->left = nullptr;
		this->right = nullptr;
	}
};

template <class T>
class binary_search_tree {
private:
	node<T>* root;

public:
	binary_search_tree() {
		this->root = nullptr;
	}

	void insert(T data) {
		node<T>* new_node = new node<T>(data);
		if (this->root == nullptr) {
			this->root = new_node;
		}
		else {
			node<T>* current = this->root;
			node<T>* parent = nullptr;
			while (current != nullptr) {
				parent = current;
				if (data < current->data) {
					current = current->left;
				}
				else {
					current = current->right;
				}
			}
			if (data < parent->data) {
				parent->left = new_node;
			}
			else {
				parent->right = new_node;
			}
		}
	}

	void remove(T data) {
		node<T>* current = this->root;
		node<T>* parent = nullptr;
		while (current != nullptr && current->data != data) {
			parent = current;
			if (data < current->data) {
				current = current->left;
			}
			else {
				current = current->right;
			}
		}
		if (current == nullptr) {
			return;
		}
		if (current->left == nullptr && current->right == nullptr) {
			if (current == this->root) {
				this->root = nullptr;
			}
			else if (current == parent->left) {
				parent->left = nullptr;
			}
			else {
				parent->right = nullptr;
			}
			delete current;
		}
		else if (current->left == nullptr) {
			if (current == this->root) {
				this->root = current->right;
			}
			else if (current == parent->left) {
				parent->left = current->right;
			}
			else {
				parent->right = current->right;
			}
			delete current;
		}
		else if (current->right == nullptr) {
			if (current == this->root) {
				this->root = current->left;
			}
			else if (current == parent->left) {
				parent->left = current->left;
			}
			else {
				parent->right = current->left;
			}
			delete current;
		}
		else {
			node<T>* successor = current->right;
			parent = nullptr;
			while (successor->left != nullptr) {
				parent = successor;
				successor = successor->left;
			}
			current->data = successor->data;
			if (parent != nullptr) {
				parent->left = successor->right;
			}
			else {
				current->right = successor->right;
			}
			delete successor;
		}
	}

	node<T>* search(T data) {
		node<T>* current = this->root;
		while (current != nullptr && current->data != data) {
			if (data < current->data) {
				current = current->left;
			}
			else {
				current = current->right;
			}
		}
		return current;
	}

	int height(node<T>* current) {
		if (current == nullptr) {
			return 0;
		}
		int left_height = this->height(current->left);
		int right_height = this->height(current->right);
		return 1 + (left_height > right_height ? left_height : right_height);
	}

	int height() {
		return this->height(this->root);
	}

	int size(node<T>* current) {
		if (current == nullptr) {
			return 0;
		}
		return 1 + this->size(current->left) + this->size(current->right);
	}

	int size() {
		return this->size(this->root);
	}

	void inorder(node<T>* current) {
		if (current != nullptr) {
			this->inorder(current->left);
			cout << current->data << " ";
			this->inorder(current->right);
		}
	}

	void inorder() {
		this->inorder(this->root);
	}

	void preorder(node<T>* current) {
		if (current != nullptr) {
			cout << current->data << " ";
			this->preorder(current->left);
			this->preorder(current->right);
		}
	}

	void preorder() {
		this->preorder(this->root);
	}

	void postorder(node<T>* current) {
		if (current != nullptr) {
			this->postorder(current->left);
			this->postorder(current->right);
			cout << current->data << " ";
		}
	}

	void postorder() {
		this->postorder(this->root);
	}
};