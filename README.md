# Homework - Linked List Generalized Methods 

Brad Peterson – Weber State University 
 
Goal: To understand how to work with basic methods of a doubly linked list. 

Assignment: Complete the .cpp file so that all tests succeed. Please read the instructions for these methods carefully.  I will 
be grading based on your ability to meet these requirements.   
 
This assignment requires properly linking up a doubly linked list as you add and remove items. You must remember the 
backwards pointer as well as the forward pointer. Note also that many students use a count data member as a crutch, and so 
this assignment has removed the count data member entirely. You cannot put it back in.  
In the following file, complete the following methods: 
 
 
• T get(const unsigned int index) const.   This method accepts an integer.  The method should then 
traverse to and return the kth node in the list.  This is also zero based.  It should throw an error (i.e. throw 
std::out_of_range) if the index is invalid. 

• T& operator[](const unsigned int index) const.   This is the overloaded [] operator.  It is just a 
method, don’t let the syntax scare you.  It’s just a method that accepts an integer.  This method is very similar to 
get.  It should return the node’s value by reference (you don’t have to do anything special for this, the T& returns 
it by reference for you).  It should throw an error (i.e. throw std::out_of_range) if the index is invalid. 

• void insert (const unsigned int index, const T& value).  This method accepts an integer and a 
value.  The method will insert a new node at that index.  Anything already at that index is automatically shifted up 
by one index.  It can also insert at position 0 (before all nodes), and at a position just after the last node.  This index 
is zero based, meaning it starts counting from zero.  It cannot accept indexes past the end of the list. 

• void remove(const unsigned int index).   This method accepts an integer.  The method should then 
traverse to and delete the kth node in the list.  This is zero based.  Make sure to handle all scenarios (empty list, one 
node, first node, last node, and the general scenario). 

• void removeAllInstances(const T& value).   This method accepts a value.  The method should then 
remove all instances of that value.  It cannot iterate down the list more than once, or in other words, it must 
traverse while it deletes.  It cannot loop which calls another method to loop and find a value to delete.  (Some 
students have created their own private method which accepts a reference to the node pointer, then updates that 
pointer to point to the next node in line.  Note that the pointer must be passed in by reference, so that the caller can 
have the updated pointer as well.)  
 
All methods should use a linked list utilizing shared pointers.  

For each of these, remember to draw out the algorithm on paper, and trace the process through an exact sequence of steps.  
Also, it's highly effective to organize methods into sections of scenarios, going from the most specific to the most general. 


== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)

requires properly linking up a doubly linked list as you add and remove items. You must remember the backwards pointer as well as the forward pointer. Note also that many people use a count data member as a crutch, and so this code has removed the count data member entirely. You cannot put it back in. In the following file, complete the following methods: • T get(const unsigned int index) const. This method accepts an integer. The method should then traverse to and return the kth node in the list. This is also zero based. It should throw an error (i.e. throw std::out_of_range) if the index is invalid. • T& operator[](const unsigned int index) const. This is the overloaded [] operator. It is just a method, don’t let the syntax scare you. It’s just a method that accepts an integer. This method is very similar to get. It should return the node’s value by reference (you don’t have to do anything special for this, the T& returns it by reference for you). It should throw an error (i.e. throw std::out_of_range) if the index is invalid. • void insert (const unsigned int index, const T& value). This method accepts an integer and a value. The method will insert a new node at that index. Anything already at that index is automatically shifted up by one index. It can also insert at position 0 (before all nodes), and at a position just after the last node. This index is zero based, meaning it starts counting from zero. It cannot accept indexes past the end of the list. • void remove(const unsigned int index). This method accepts an integer. The method should then traverse to and delete the kth node in the list. This is zero based. This method should not use counters. This method should not indexes. The remove method should have no throws in the method. Make sure to handle all scenarios (empty list, one node, first node, last node, and the general scenario). • void removeAllInstances(const T& value). This method accepts a value. The method should then remove all instances of that value. It cannot iterate down the list more than once, or in other words, it must traverse while it deletes. It cannot loop which calls another method to loop and find a value to delete. (Some students have created their own private method which accepts a reference to the node pointer, then updates that pointer to point to the next node in line. Note that the pointer must be passed in by reference, so that the caller can have the updated pointer as well.) All methods should use a linked list utilizing shared pointers.
