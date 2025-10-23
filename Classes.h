#include <iostream>
#include <fstream>
#include <string>
using namespace std; 
class Node { 
public: 
    int data; 
    Node* next; 
    Node(int value) { 
        data = value; 
        next = nullptr; 
    } 
}; 
class LinkedList { 
private: 
    Node* head; 
public: 
    LinkedList() { 
        head = nullptr; 
    } 
    ~LinkedList() { 
        Node* current = head; 
        while (current != nullptr) { 
            Node* nextNode = current->next; 
            delete current; 
            current = nextNode; 
        } 
    } 
    Node* iterate(int position) { 
        if (position < 0) return nullptr; 
        Node* current = head; 
        int index = 0; 
        while (current != nullptr && index < position) { 
            current = current->next; 
            index++; 
        } 
        return current; 
    } 
    void insertAt(int position, int value) { 
        Node* newNode = new Node(value); 
        if (position <= 0 || head == nullptr) { 
            newNode->next = head; 
            head = newNode; 
            return; 
        } 
        Node* prev = iterate(position - 1); 
        if (prev == nullptr) { 
            append(value); 
            delete newNode;
            return; 
        } 
        newNode->next = prev->next; 
        prev->next = newNode; 
    } 
    void prepend(int value) { 
        insertAt(0, value); 
    } 
    void append(int value) { 
        if (head == nullptr) { 
            head = new Node(value); 
            return; 
        } 
        Node* last = iterate(size() - 1); 
        last->next = new Node(value); 
    } 
    Node* find(int value) { 
        Node* temp = head; 
        while (temp != nullptr) { 
            if (temp->data == value) 
                return temp; 
            temp = temp->next; 
        } 
        return nullptr; 
    } 
    bool contains(int value) { 
        return find(value) != nullptr; 
    } 
    bool remove(int value) { 
        if (head == nullptr) return false; 
        if (head->data == value) { 
            Node* temp = head; 
            head = head->next; 
            delete temp; 
            return true; 
        } 
        int index = 0; 
        Node* current = head; 
        while (current != nullptr && current->next != nullptr) { 
            if (current->next->data == value) { 
                Node* target = current->next; 
                current->next = target->next; 
                delete target; 
                return true; 
            } 
            current = current->next; 
            index++; 
        } 
        return false; 
    } 
    // Remove from position 
    //bool removeAtPos(int value) { 
    //}
    // Remove from position 
    bool removeFirst(){ 
    	if (head == nullptr){
        	return false;
    	}else{
        	Node* temp = head;
        	head = head->next;
        	delete temp;
        	return true;	
	} 
	return false;
    } 
    // Remove from position 
    //bool removeLast() { 
    //} 
    // Get size 
    int size() { 
        int count = 0; 
        Node* temp = head; 
        while (temp != nullptr) { 
            count++; 
            temp = temp->next; 
        } 
        return count; 
    } 
    // Display 
    void display() { 
        Node* temp = head; 
        while (temp != nullptr) { 
            cout << temp->data << " -> "; 
            temp = temp->next; 
        } 
        cout << "NULL" << endl; 
    } 
}; 
class Queue {
private:
    LinkedList list;
public:
    void enqueue(int value) {
        list.append(value); //Add to end
    }
    int dequeue() {
        Node* first = list.iterate(0);
        if (first == nullptr){
		return -1;
	}
        int val = first->data;
        list.removeFirst(); //Remove from front
        return val;
    }
    bool isEmpty() {
        return list.size() == 0;
    }
    void display() {
        cout << "Queue: ";
        list.display();
    }
};

class Stack {
private:
    LinkedList list;
public:
    void push(int value) {
        list.prepend(value); //Add to front
    }
    int pop() {
        Node* first = list.iterate(0);
        if (first == nullptr){ 
		return -1;
	}
        int val = first->data;
        list.removeFirst(); //Remove from front
        return val;
    }
    bool isEmpty() {
        return list.size() == 0;
    }
    void display() {
        cout << "Stack: ";
        list.display();
    }
};
