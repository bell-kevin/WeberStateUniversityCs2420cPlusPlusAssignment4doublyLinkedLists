//Copyright 2023, Bradley Peterson, Weber State University, All rights reserved. (2/2023)
#include "linkedlist.hpp"
#include <sstream>
#include <chrono>
#include <iostream>
#include <set>
#include <stdexcept>
#include <cstring>
#include <string>

using std::cin;
using std::cout;
using std::cerr;
using std::endl;
using std::string;
using std::stringstream;
using std::set;
using std::stoi;

//This helps with testing, do not modify.
bool checkTest(int testNum, int& correct, int whatItShouldBe, int whatItIs) {

  if (whatItShouldBe == whatItIs) {
    correct++;
    cout << "Passed " << testNum << endl;
    return true;
  }
  else {
    cout << "***Failed test " << testNum << " *** " << endl << "   Output was " << whatItIs << endl << "   Output should have been " << whatItShouldBe << endl;
    cout << "The unit test checker is closing down the program now due to a failed test" << endl;
    exit(1);
    return false;
  }
}


//This helps with testing, comment it in when ready, but do not modify the code.
bool checkTest(int testNum, int& correct, string whatItShouldBe, string whatItIs) {

  if (whatItShouldBe == whatItIs) {
    correct++;
    cout << "Passed " << testNum << endl;
    return true;
  }
  else {
    if (whatItShouldBe == "") {
      cout << "***Failed test " << testNum << " *** " << endl << "   Output was " << whatItIs << endl << "   Output should have been blank. " << endl;
    }
    else {
      cout << "***Failed test " << testNum << " *** " << endl << "   Output was " << whatItIs << endl << "   Output should have been " << whatItShouldBe << endl;
    }
    cout << "The unit test checker is closing down the program now due to a failed test" << endl;
    exit(1);
    return false;
  }
}

//This helps with testing, do not modify.
bool checkTestMemory(int testNum, int& correct, int whatItShouldBe, int whatItIs) {

  if (whatItShouldBe == whatItIs) {
    correct++;
    cout << "Passed " << testNum << endl;
    return true;
  }
  else {
    cout << "***Failed test " << testNum << ". You have a memory leak. " << endl;
    return false;
  }
}

//This helps with testing, do not modify.
bool checkTestMemory2(int testNum, int& correct, int beforeTotalCopyCalls, int afterTotalCopyCalls) {

  if (beforeTotalCopyCalls == afterTotalCopyCalls) {
    correct++;
    cout << "Passed " << testNum << endl;
    return true;
  }
  else {
    cout << "***Failed test " << testNum << "You didn't move the pointers around, you copied values " << (afterTotalCopyCalls - beforeTotalCopyCalls) << " times." << endl;
    return false;
  }
}

//This helps with testing, do not modify.
bool testGet() {

  int testNum = 1;
  int correct = 0;
  cout << "--------testGet Tests--------" << endl;

  DoublyLinkedList<int>* d = new DoublyLinkedList<int>;
  for (int i = 10; i < 20; i++) {
    d->pushBack(i);
  }

  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13 14 15 16 17 18 19", d->getListAsString()); // 1
  checkTest(testNum++, correct, "19 18 17 16 15 14 13 12 11 10", d->getListBackwardsAsString()); // 2

  //Test retrieving items. 
  int item = d->get(0);
  checkTest(testNum++, correct, 10, item); // 3

  item = d->get(5);
  checkTest(testNum++, correct, 15, item); // 4

  item = d->get(9);
  checkTest(testNum++, correct, 19, item); // 5

  //Make sure the list was undisturbed during this time
  checkTest(testNum++, correct, "10 11 12 13 14 15 16 17 18 19", d->getListAsString()); // 6

  //Try to access out of bounds.  
  string caughtError = "";
  try {
    int item = d->get(-1);
  }
  catch (std::out_of_range&) {
    caughtError = "caught";
  }
  checkTest(testNum++, correct, "caught", caughtError); // 7

  try {
    int item = d->get(100);
  }
  catch (std::out_of_range&) {
    caughtError = "caught";
  }
  checkTest(testNum++, correct, "caught", caughtError); // 8

  delete d;

  d = new DoublyLinkedList<int>;
  d->pushBack(18);
  item = d->get(0);
  checkTest(testNum++, correct, 18, item); // 9
  delete d;
  
  return testNum - 1 == correct;

}

//This helps with testing, do not modify.
bool testSquareBrackets() {
  
  int testNum = 1;
  int correct = 0;
  cout << "--------testSquareBrackets Tests--------" << endl;

  DoublyLinkedList<int> d;
  for (int i = 10; i < 20; i++) {
    d.pushBack(i);
  }

  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13 14 15 16 17 18 19", d.getListAsString()); // 1
  checkTest(testNum++, correct, "19 18 17 16 15 14 13 12 11 10", d.getListBackwardsAsString()); // 2

  //Test retrieving items. 
  int item = d[0];

  checkTest(testNum++, correct, 10, item); // 3

  item = d[5];
  checkTest(testNum++, correct, 15, item); // 4

  item = d[9];
  checkTest(testNum++, correct, 19, item); // 5

  //Make sure the list was undisturbed during this time
  checkTest(testNum++, correct, "10 11 12 13 14 15 16 17 18 19", d.getListAsString()); // 6
  checkTest(testNum++, correct, "19 18 17 16 15 14 13 12 11 10", d.getListBackwardsAsString()); // 7

  //now test the return by reference
  d[1] = 1000;
  
  checkTest(testNum++, correct, "10 1000 12 13 14 15 16 17 18 19", d.getListAsString()); // 8
  checkTest(testNum++, correct, "19 18 17 16 15 14 13 12 1000 10", d.getListBackwardsAsString()); // 9

  //Try to access out of bounds.  
  string caughtError = "";
  try {
    int item = d[-1];
  }
  catch (std::out_of_range&) {
    caughtError = "caught";
  }
  checkTest(testNum++, correct, "caught", caughtError); // 10

  try {
    int item = d[100];
  }
  catch (std::out_of_range&) {
    caughtError = "caught";
  }
  checkTest(testNum++, correct, "caught", caughtError); // 11

  return testNum - 1 == correct;
}

//This helps with testing, do not modify.
bool testInsert() {
  
  int testNum = 1;
  int correct = 0;
  cout << "--------testInsert Tests--------" << endl;

  DoublyLinkedList<int>* s = new DoublyLinkedList<int>();
  for (int i = 10; i < 20; i++) {
    s->pushBack(i);
  }

  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13 14 15 16 17 18 19", s->getListAsString()); // 1
  checkTest(testNum++, correct, "19 18 17 16 15 14 13 12 11 10", s->getListBackwardsAsString()); // 2

  s->insert(3, 33);

  checkTest(testNum++, correct, "10 11 12 33 13 14 15 16 17 18 19", s->getListAsString()); // 3
  checkTest(testNum++, correct, "19 18 17 16 15 14 13 33 12 11 10", s->getListBackwardsAsString()); // 4

  s->insert(5, 55);

  checkTest(testNum++, correct, "10 11 12 33 13 55 14 15 16 17 18 19", s->getListAsString()); // 5
  checkTest(testNum++, correct, "19 18 17 16 15 14 55 13 33 12 11 10", s->getListBackwardsAsString()); // 6


  s->insert(0, 9);

  checkTest(testNum++, correct, "9 10 11 12 33 13 55 14 15 16 17 18 19", s->getListAsString()); // 7
  checkTest(testNum++, correct, "19 18 17 16 15 14 55 13 33 12 11 10 9", s->getListBackwardsAsString()); // 8

  s->insert(13, 20);

  checkTest(testNum++, correct, "9 10 11 12 33 13 55 14 15 16 17 18 19 20", s->getListAsString()); // 9
  checkTest(testNum++, correct, "20 19 18 17 16 15 14 55 13 33 12 11 10 9", s->getListBackwardsAsString()); // 10

  delete s;

  s = new DoublyLinkedList<int>();

  s->insert(0, 42);
  checkTest(testNum++, correct, "42", s->getListAsString()); // 11
  checkTest(testNum++, correct, "42", s->getListBackwardsAsString()); // 12

  s->insert(1, 82);
  checkTest(testNum++, correct, "42 82", s->getListAsString()); // 13
  checkTest(testNum++, correct, "82 42", s->getListBackwardsAsString()); // 14

  delete s;
  return testNum - 1 == correct;
}

//This helps with testing, do not modify.
bool testRemove() {

  int testNum = 1;
  int correct = 0;
  cout << "--------testRemove Tests--------" << endl;

  DoublyLinkedList<int>* d = new DoublyLinkedList<int>;
  for (int i = 10; i < 17; i++) {
    d->pushBack(i);
  }

  //Test just to make sure the data went in the list. 
  checkTest(testNum++, correct, "10 11 12 13 14 15 16", d->getListAsString()); // 1
  checkTest(testNum++, correct, "16 15 14 13 12 11 10", d->getListBackwardsAsString()); // 2

  //Test deleting first items. 
  d->remove(0);
  checkTest(testNum++, correct, "11 12 13 14 15 16", d->getListAsString()); // 3
  checkTest(testNum++, correct, "16 15 14 13 12 11", d->getListBackwardsAsString()); // 4

  d->remove(0);
  checkTest(testNum++, correct, "12 13 14 15 16", d->getListAsString()); // 5
  checkTest(testNum++, correct, "16 15 14 13 12", d->getListBackwardsAsString()); // 6

  //Test deleting a middle item
  d->remove(2);
  checkTest(testNum++, correct, "12 13 15 16", d->getListAsString()); // 7
  checkTest(testNum++, correct, "16 15 13 12", d->getListBackwardsAsString()); // 8

  //Test deleting last itmes
  d->remove(3);
  checkTest(testNum++, correct, "12 13 15", d->getListAsString()); // 9
  checkTest(testNum++, correct, "15 13 12", d->getListBackwardsAsString()); // 10

  d->remove(2);
  checkTest(testNum++, correct, "12 13", d->getListAsString()); // 11
  checkTest(testNum++, correct, "13 12", d->getListBackwardsAsString()); // 12

  //Test deleting a Kth element that doesn't exist.
  d->remove(500);
  checkTest(testNum++, correct, "12 13", d->getListAsString()); // 13
  checkTest(testNum++, correct, "13 12", d->getListBackwardsAsString()); // 14

  //Test deleting a last item
  d->remove(1);
  checkTest(testNum++, correct, "12", d->getListAsString()); // 15
  checkTest(testNum++, correct, "12", d->getListBackwardsAsString()); // 16

  //Test deleting item that doesn't exist
  d->remove(1);
  checkTest(testNum++, correct, "12", d->getListAsString()); // 17
  checkTest(testNum++, correct, "12", d->getListBackwardsAsString()); // 18

  //Test deleting item on the first
  d->remove(0);
  checkTest(testNum++, correct, "The list is empty.", d->getListAsString()); // 19

  //Test attempting to delete from an empty list
  d->remove(0);
  checkTest(testNum++, correct, "The list is empty.", d->getListAsString()); // 20

  delete d;
  return testNum - 1 == correct;
}

//This helps with testing, do not modify.
bool testRemoveAllInstances() {

  int testNum = 1;
  int correct = 0;
  cout << "--------testRemoveAllInstances Tests--------" << endl;

  DoublyLinkedList<int>* d = new DoublyLinkedList<int>;

  d->pushBack(4);
  d->pushBack(2);
  d->pushBack(6);
  d->pushBack(5);
  d->pushBack(6);
  d->pushBack(9);

  //Do a delete, test it.
  d->removeAllInstances(6);
  checkTest(testNum++, correct, "4 2 5 9", d->getListAsString()); // 1
  checkTest(testNum++, correct, "9 5 2 4", d->getListBackwardsAsString()); // 2

  delete d;
  d = new DoublyLinkedList<int>;
  d->pushBack(4);
  d->pushBack(2);
  d->pushBack(3);
  d->pushBack(4);
  d->pushBack(4);
  d->pushBack(4);
  d->pushBack(9);
  d->removeAllInstances(4);
  checkTest(testNum++, correct, "2 3 9", d->getListAsString()); // 3
  checkTest(testNum++, correct, "9 3 2", d->getListBackwardsAsString()); // 4

  delete d;
  d = new DoublyLinkedList<int>;
  d->pushBack(3);
  d->pushBack(3);
  d->pushBack(3);
  d->pushBack(8);
  d->pushBack(2);
  d->pushBack(3);
  d->pushBack(3);
  d->pushBack(3);
  d->removeAllInstances(3);
  checkTest(testNum++, correct, "8 2", d->getListAsString()); // 5
  checkTest(testNum++, correct, "2 8", d->getListBackwardsAsString()); // 6

  delete d;
  d = new DoublyLinkedList<int>;
  d->pushBack(9);
  d->pushBack(9);
  d->pushBack(4);
  d->pushBack(2);
  d->pushBack(9);
  d->pushBack(9);
  d->pushBack(5);
  d->pushBack(1);
  d->pushBack(9);
  d->pushBack(2);
  d->pushBack(9);
  d->pushBack(9);

  //Do a delete, test it.
  d->removeAllInstances(9);
  checkTest(testNum++, correct, "4 2 5 1 2", d->getListAsString()); // 7
  checkTest(testNum++, correct, "2 1 5 2 4", d->getListBackwardsAsString()); // 8

  //Test deleting something that doesn't exist
  d->removeAllInstances(7);
  checkTest(testNum++, correct, "4 2 5 1 2", d->getListAsString()); // 9
  checkTest(testNum++, correct, "2 1 5 2 4", d->getListBackwardsAsString()); // 10

  //A few more tests
  d->removeAllInstances(2);
  checkTest(testNum++, correct, "4 5 1", d->getListAsString()); // 11
  checkTest(testNum++, correct, "1 5 4", d->getListBackwardsAsString()); // 12

  d->removeAllInstances(4);
  checkTest(testNum++, correct, "5 1", d->getListAsString()); // 13
  checkTest(testNum++, correct, "1 5", d->getListBackwardsAsString()); // 14

  d->removeAllInstances(5);
  checkTest(testNum++, correct, "1", d->getListAsString()); // 15

  d->removeAllInstances(1);
  checkTest(testNum++, correct, "The list is empty.", d->getListAsString()); // 16

  //retest deleting something that doesn't exist.
  d->removeAllInstances(7);
  checkTest(testNum++, correct, "The list is empty.", d->getListAsString()); // 17
  delete d;

  //Now ramp it up and do some huge tests.  Start by timing how long a smaller approach takes.
  d = new DoublyLinkedList<int>;
  //Fill the list with a pattern of
  //1 2 2 3 3 3 4 4 4 4 1 2 2 3 3 3 4 4 4 4 ...
  cout << endl << "Preparing for testRemoveAllInstances #18, placing 50,000 numbers into the linked list to see how long things take." << endl;
  for (int i = 0; i < 20000; i++) {
    for (int j = 0; j < i % 4 + 1; j++) {
      d->pushBack(i % 4 + 1);
    }
  }
  cout << "    Calling removeAllInstances to remove 15,000 3s in the list." << endl;
  //delete all the 3s.
  auto start = std::chrono::high_resolution_clock::now();
  d->removeAllInstances(3);
  auto end = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::micro> diff = end - start;
  double benchmarkTime = diff.count() / 1000.0;
  cout << "    Removing 15,000 3s took " << benchmarkTime << " milliseconds." << endl;
  cout << "    So we will assume removing 30,000 3s then should be double that..." << endl;
  cout << "	 about " << benchmarkTime << " * 2 = " << (benchmarkTime * 2) << " milliseconds if done correctly." << endl;
  delete d;

  cout << "Starting testRemoveAllInstances #18, filling in 100,000 numbers into the linked list to get it started." << endl;
  d = new DoublyLinkedList<int>;
  //Fill the list with a pattern of
  //1 2 2 3 3 3 4 4 4 4 1 2 2 3 3 3 4 4 4 4 ...
  for (int i = 0; i < 40000; i++) {
    for (int j = 0; j < i % 4 + 1; j++) {
      d->pushBack(i % 4 + 1);
    }
  }
  cout << "    Finished inserting 100,000 numbers." << endl;
  cout << "    Calling removeAllInstances to remove 30,000 3s.  This should take about " << (benchmarkTime * 2) << " milliseconds." << endl;
  //delete all the 3s.
  start = std::chrono::high_resolution_clock::now();
  d->removeAllInstances(3);
  end = std::chrono::high_resolution_clock::now();
  diff = end - start;
  double actualTime = diff.count() / 1000.0;
  if (actualTime < (benchmarkTime * 2 * 1.5)) { //The 1.5 gives an extra 50% wiggle room
    cout << "Passed testRemoveAllInstances #" << testNum << ", completed removeAllInstances in " << actualTime << " milliseconds." << endl;
    correct++;
    testNum++;
  }
  else {
    cout << "*** Failed testRemoveAllInstances #" << testNum << ", removeAllInstances took " << actualTime
      << " milliseconds." << endl;
    cout << "*** This which is much worse than the expected " << (benchmarkTime * 2) << " milliseconds." << endl;
  }
  delete d;
  return testNum - 1 == correct;
}

int main(int argc, char** argv) {

  int test = 0;
  int count = 0;

  if (argc > 1) {
    test = stoi(argv[1]);
  }
  switch (test) {
  case 0:
    if (testGet()) count++;
    if (testSquareBrackets()) count++;
    if (testInsert()) count++;
    if (testRemove()) count++;
    if (testRemoveAllInstances()) count++;
    cout << "----------------" << endl;
    cout << "Passed " << count << " out of 5 group tests" << endl;
    cout << "--End of tests--" << endl;
    return count != 5;
  case 1:
    return !testGet();
  case 2:
    return !testSquareBrackets();
  case 3:
    return !testInsert();
  case 4:
    return !testRemove();
  case 5:
    return !testRemoveAllInstances();
  }
}

