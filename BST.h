#pragma once
template<typename T>

class BST {
private:
	template <typename U>
	struct node {
		U val;
		node<U>* left, * right, * parent;
	};
	node<T>* head;
	int s;
public:
	BST() {
		head = new node<T>;
		head->left = head;
		head->right = head;
		head->parent = head;
	}
	void insert(const T& v) {
		node<T>* temp;
		temp = new node<T>;
		temp->val = v;
		if (head->parent == head) {
			temp->left = head;
			temp->right = head;
			temp->parent = head;

			head->left = temp;
			head->right = temp;
			head->parent = temp;
			s++;
		}
		else {
			node<T>* temp1;
			temp1 = head->parent;
			while (true) {
				if (temp1->val >= v) {
					if (temp1->left == head) {
						temp->left = head;
						temp->right = head;
						temp->parent = temp1;

						temp1->left == temp;
						
						head->left = temp;
						s++;
						break;
					}
					else {
						temp1 = temp1->left;
					}
				}
				else {
					if (temp1->right == head) {
						temp->left = head;
						temp->right = head;
						temp->parent = temp1;

						temp1->right == temp;

						head->right = temp;
						s++;
						break;
					}
					else {
						temp1 = temp1->right;
					}
				}
			}
		}

	}

	bool find(const T& v) {
		node<T>* temp;
		temp = head->parent;
		while (temp != head) {
			if (temp->val == v) {
				return true;
			}

			else if(temp->val > v) {
				if (temp->left == head) {
					return false;
				}
				else {
					temp = temp->left;
				}
			}
			else {
				if (temp->right == head) {
					return false;
				}
				else {
					temp = temp->right;
				}
			}
		}
		return false;
	}


	bool empty() {
		return head->parent == head;
	}


	int size() {
		return s;
	}
	
};


