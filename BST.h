#pragma once
template<typename T>

class set {
private:
	template <typename U>
	struct node {
		U val;
		node<U>* left, * right, * parent;
		bool is_Head;
	};
	node<T>* head;
	
	int s;
public:
	class iterator {
	private:
		node<T>* ptr;
		node<T>* head;
		friend class set;
	public:
		iterator(node<T>* p) {
			ptr = p;
		}
		T& operator*() {
			return ptr->val;
		}

		iterator& operator++() {
			if (!ptr->right->is_Head) {
				ptr = ptr->right;
				while (!ptr->left->is_Head) {
					ptr = ptr->left;
				}
			}
			else {
				while (ptr != ptr->parent->left && !ptr->parent->is_Head) {
					ptr = ptr->parent;
				}
				ptr = ptr->parent;
				
			}
			return *this;

		}

		bool operator == (const iterator& other) {
			return ptr == other.ptr;
		}

		bool operator != (const iterator& other) {
			return ptr != other.ptr;
		}

		set& operator=(const set& other) {
			
		}

	};
	set() {
		head = new node<T>;
		head->left = head;
		head->right = head;
		head->parent = head;
		head->is_Head = true;
		s=0;
	}
	void insert(const T& v) {
		node<T>* temp;
		temp = new node<T>;
		temp->val = v;
		temp->is_Head = false;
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

						if(head->left->val >= v)
							head->left = temp;

						temp1->left = temp;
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

						if (head->right->val < v)
							head->right = temp;

						temp1->right = temp;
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

	iterator erase(iterator& pos) {
		auto itTemp = pos.ptr;
		if (pos.ptr->left == head) {
			if (pos.ptr->right == head) {
				++pos;
				delete itTemp;
				return pos;
			}
			else {
				if (pos.ptr->parent == head) {
					pos.ptr->parent->parent = pos.ptr->right;
					pos.ptr->right->parent = pos.ptr->parent;
					++pos;

					delete itTemp;

					return pos;
				}
				else if (pos.ptr == pos.ptr->parent->right) {
					pos.ptr->parent->right = pos.ptr->right;
					pos.ptr->right->parent = pos.ptr->parent;
					++pos;

					delete itTemp;

					return pos;
				}
				else {
					pos.ptr->parent->left = pos.ptr->right;
					pos.ptr->right->parent = pos.ptr->parent;

					++pos;

					delete itTemp;

					return pos;
				}

			}
		}
		else{
			if (pos.ptr->right == head) {
				if (pos.ptr->parent == head) {
					pos.ptr->parent->parent = pos.ptr->right;
					pos.ptr->left->parent = pos.ptr->parent;
					++pos;

					delete itTemp;

					return pos;
				}
				else if (pos.ptr == pos.ptr->parent->right) {
					pos.ptr->parent->right = pos.ptr->right;
					pos.ptr->right->parent = pos.ptr->parent;
					++pos;

					delete itTemp;

					return pos;
				}
				else {
					pos.ptr->parent->left = pos.ptr->right;
					pos.ptr->right->parent = pos.ptr->parent;
					++pos;

					delete itTemp;

					return pos;
				}
			}
			else {
				if (pos.ptr->right->left == head) {
					if (pos.ptr->parent == head) {
						pos.ptr->parent->parent = pos.ptr->right;
						pos.ptr->left->parent = pos.ptr->right;
						pos.ptr->right->parent = pos.ptr->parent;
						++pos;

						delete itTemp;

						return pos;
					}
				}
				while()
			}
		}
	}
		

	bool find(const T& v) {
		node<T>* temp;
		if (head->parent != head)
		{
			temp = head->parent;
			while (true) {
				if (temp->val == v) {
					return true;
				}

				else if (temp->val > v) {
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
		}
		return false;
	}


	bool empty() {
		return head->parent == head;
	}


	int size() {
		return s;
	}
	iterator begin() {
		return iterator(head->left);
	}
	
	iterator end() {
		return iterator(head);
	}

};


