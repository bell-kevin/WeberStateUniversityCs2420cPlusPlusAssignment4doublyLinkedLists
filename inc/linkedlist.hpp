#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>
#include <string>
#include <sstream>

using std::string;
using std::cin;
using std::cout;
using std::cerr;
using std::endl;
using std::stringstream;

//******************
//The node class
//******************
template <typename T>
class Node {
public:
  T data{};
  Node<T>* prev{ nullptr };
  Node<T>* next{ nullptr };

};


//******************
//The linked list base class
//******************
template <typename T>
class DoublyLinkedListBase {
public:

  //public members of the DoublyLinkedList class
  ~DoublyLinkedListBase();
  string getListAsString();
  string getListBackwardsAsString();
  void pushFront(const T&);
  void pushBack(const T&);
  T get(const unsigned int index) const { cerr << "Error: You didn't override this base class method yet" << endl; T temp{}; return temp; }
  T& operator[](const unsigned int index) const { cerr << "Error: You didn't override this base class method yet" << endl; T temp{}; return temp; }
  void insert(const unsigned int index, const T& value) { cerr << "Error: You didn't override this base class method yet" << endl; }
  void remove(const unsigned int index) { cerr << "Error: You didn't override this base class method yet" << endl; }
  void removeAllInstances(const T& value) { cerr << "Error: You didn't override this base class method yet" << endl; }

protected:

  Node<T>* head{ nullptr };
  Node<T>* tail{ nullptr };

};

template <typename T>// destructor
DoublyLinkedListBase<T>::~DoublyLinkedListBase() {
  Node<T>* temp = this->head;

  while (head) {
    head = head->next;
    delete temp;
    temp = head;
  }
}

template <typename T>
void DoublyLinkedListBase<T>::pushFront(const T& item) {
  Node<T>* temp = new Node<T>();

  temp->data = item;
  if (!head) {
    // Scenario: List is empty
    tail = temp;
  }
  else {
    head->prev = temp;
    temp->next = head;
  }
  head = temp;
}

template <typename T>
void DoublyLinkedListBase<T>::pushBack(const T& item) {
  Node<T>* temp = new Node<T>();

  temp->data = item;
  if (!head) {
    // Scenario: List is empty
    head = temp;
  }
  else {
    tail->next = temp;
    temp->prev = tail;
  }
  tail = temp;
}


//This method helps return a string representation of all nodes in the linked list, do not modify.
template <typename T>
string DoublyLinkedListBase<T>::getListAsString() {
  stringstream ss;
  if (!head) {
    ss << "The list is empty.";
  }
  else {

    Node<T>* currentNode{ head };
    ss << currentNode->data;
    currentNode = currentNode->next;

    while (currentNode) {
      ss << " " << currentNode->data;
      currentNode = currentNode->next;
    };
  }
  return ss.str();
}

//This method helps return a string representation of all nodes in the linked list, do not modify.
template <typename T>
string DoublyLinkedListBase<T>::getListBackwardsAsString() {
  stringstream ss;
  if (!head) {
    ss << "The list is empty.";
  }
  else {

    Node<T>* currentNode{ tail };
    ss << currentNode->data;
    currentNode = currentNode->prev;

    while (currentNode) {
      ss << " " << currentNode->data;
      currentNode = currentNode->prev;
    };
  }
  return ss.str();
}

//Copyright 2023, Bradley Peterson, Weber State University, All rights reserved. (Feb 2023)
//**********************************
//Write your code below here
//**********************************
template <typename T>
class DoublyLinkedList : public DoublyLinkedListBase<T> {

public:
  T get(const unsigned int index) const;
  T& operator[](const unsigned int index) const;
  void insert(const unsigned int index, const T& value);
  void remove(const unsigned int index);
  void removeAllInstances(const T& value);

  
private:

};

template <typename T>
T DoublyLinkedList<T>::get(const unsigned int index) const {
    Node<T>* temp = this->head;
    unsigned int i = 0;
    while (temp && i < index) {
        temp = temp->next;
        i++;
    }
    if (!temp) {
        throw std::out_of_range("invalid index");
    }
    return temp->data;
}


  
template <typename T>
T& DoublyLinkedList<T>::operator[](const unsigned int index) const {
    Node<T>* temp = this->head;
    unsigned int i = 0;
    while (temp && i < index) {
        temp = temp->next;
        i++;
    }
    if (!temp) {
        throw std::out_of_range("invalid index");
    }
    return temp->data;
}

template <typename T>
void DoublyLinkedList<T>::insert(const unsigned int index, const T& value) {
    Node<T>* newNode = new Node<T>();
    newNode->data = value;
    if (index == 0) {
        // insert at the beginning
        newNode->next = this->head;
        if (this->head) {
            this->head->prev = newNode;
        }
        this->head = newNode;
        if (!this->tail) {
            this->tail = newNode;
        }
    } else {
        // insert in the middle or at the end
        Node<T>* temp = this->head;
        unsigned int i = 0;
        while (temp && i < index - 1) {
            temp = temp->next;
            i++;
        }
        if (!temp) {
            throw std::out_of_range("invalid index");
        }
        newNode->next = temp->next;
        newNode->prev = temp;
        if (temp->next) {
            temp->next->prev = newNode;
        }
        temp->next = newNode;
        if (temp == this->tail) {
            this->tail = newNode;
        }
    }
}


template <typename T>
void DoublyLinkedList<T>::remove(const unsigned int index) {
  if (!this->head) {
    // Scenario: List is empty
    return;
  }

  if (index == 0) {
    // Scenario: Remove the head
    Node<T>* temp = this->head;
    this->head = this->head->next;
    if (this->head) {
      this->head->prev = nullptr;
    }
    else {
      // Scenario: List is now empty
      this->tail = nullptr;
    }
    delete temp;
  }
  else {
    Node<T>* currentNode = this->head;
    unsigned int currentIndex = 0;

    while (currentNode && currentIndex < index) {
      currentNode = currentNode->next;
      currentIndex++;
    }

    if (!currentNode) {
      // Scenario: Index is out of range
      return;
    }

    if (!currentNode->next) {
      // Scenario: Remove the tail
      this->tail = currentNode->prev;
      this->tail->next = nullptr;
      delete currentNode;
    }
    else {
      // Scenario: Remove a node in the middle
      currentNode->prev->next = currentNode->next;
      currentNode->next->prev = currentNode->prev;
      delete currentNode;
    }
  }
}


template <typename T>
void DoublyLinkedList<T>::removeAllInstances(const T& value) {
    Node<T>* currentNode = this->head;
    while (currentNode) {
        if (currentNode->data == value) {
            Node<T>* nodeToRemove = currentNode;
            if (nodeToRemove->prev) {
                nodeToRemove->prev->next = nodeToRemove->next;
            } else {
                this->head = nodeToRemove->next;
            }
            if (nodeToRemove->next) {
                nodeToRemove->next->prev = nodeToRemove->prev;
            } else {
                this->tail = nodeToRemove->prev;
            }
            currentNode = currentNode->next;
            delete nodeToRemove;
        } else {
            currentNode = currentNode->next;
        }
    }
}

  // some code here
 
//**********************************
//Write your code above here
//**********************************

#endif
