#include <iostream>
#include <stdlib.h>
#include <assert.h>
#include <ctime>

using namespace std;

// Needed constants
const int TOTAL_DUELS = 10000;  // number of duels to simulate
const int AARON_ODDS = 3;  // Aaron hits 1/3 of the time
const int BOB_ODDS = 2;    // Bob hits 1/2 of the time
const int CHARLIE_ODDS = 1; // Charlie hits 1/1 of the time

bool atLeastTwoAlive(bool aAlive, bool bAlive, bool cAlive);
// Input: three booleans representing whether Aaron, Bob, and Charlie are alive
// Output: true if at least two of the three are alive, false otherwise
void aaronShoots(bool& bAlive, bool& cAlive);
// Aaron Strategy 1: Aaron shoots at the most accurate shooter alive (Charlie first, then Bob)
// Input: two booleans representing whether Bob and Charlie are alive
// Output: modifies the booleans to reflect whether Bob or Charlie is alive after Aaron shoots
void altAaronShoots(bool& bAlive, bool& cAlive, int timesGone);
// Aaron Strategy 2: After missing the first shot, Aaron shoots at the most accurate shooter alive (Charlie first, then Bob)
// Input: two booleans representing whether Bob and Charlie are alive, and the number of times Aaron has gone
// Output: modifies the booleans to reflect whether Bob or Charlie is alive after Aaron shoots
void bobShoots(bool& aAlive, bool& cAlive);
// Input: two booleans representing whether Aaron and Charlie are alive
// Output: modifies the booleans to reflect whether Aaron or Charlie is alive after Bob shoots
void charlieShoots(bool& aAlive, bool& bAlive);
// Input: two booleans representing whether Aaron and Bob are alive
// Output: modifies the booleans to reflect whether Aaron or Bob is alive after Charlie shoots
int duel(bool useAaronsAlt);
// Input: a boolean representing whether Aaron uses his alternate shooting strategy
// Output: an integer representing the winner of the duel (1 for Aaron, 2 for Bob, 3 for Charlie)
void testAtLeastTwoAlive();
// Test driver for atLeastTwoAlive()
void testAaronShoots();
// Test driver for aaronShoots()
void testAltAaronShoots();
// Test driver for altAaronShoots()
void testBobShoots();
// Test driver for bobShoots()
void testCharlieShoots();
// Test driver for charlieShoots()

int main() {
  srand(time(0));  // seed the random number generator
  cout << "*** Welcome to Riggs and Brooke's Duel Simulator ***" << endl;

  testAtLeastTwoAlive();
  cout << "Starting the next test..." << endl;
  testAaronShoots();
  cout << "Starting the next test..." << endl;
  testAltAaronShoots();
  cout << "Starting the next test..." << endl;
  testBobShoots();
  cout << "Starting the next test..." << endl;
  testCharlieShoots();
  cout << "All tests passed!" << endl;

  int aaronWinsByStrategy[2] = {0,0};  // index 0 is for strategy 1, index 1 is for strategy 2
  
  for (int j = 0; j < 2; j++) {
    bool useAaronsAlt = (j == 1);  // use strategy 2 if j is 1
    int wins[3] = {0, 0, 0};  // index 0 is for Aaron, index 1 is for Bob, index 2 is for Charlie
    cout << endl << "Ready to test strategy " << j + 1 << " (run " << TOTAL_DUELS << " duels):" << endl;
    if (useAaronsAlt) {
      cout << "Aaron intentionally misses his first shot, then shoots at the most accurate shooter alive." << endl;
    }
    else {
      cout << "Aaron shoots at the most accurate shooter alive." << endl;
    }
    for (int i = 0; i < TOTAL_DUELS; i++) {
      wins[duel(useAaronsAlt) - 1]++;
    }
  
    aaronWinsByStrategy[j] = wins[0];

    cout << "Aaron won " << wins[0] << "/" << TOTAL_DUELS
         << " duels or " << 100.0 * wins[0] / TOTAL_DUELS << "%" << endl;
    cout << "Bob won " << wins[1] << "/" << TOTAL_DUELS
         << " duels or " << 100.0 * wins[1] / TOTAL_DUELS << "%" << endl;
    cout << "Charlie won " << wins[2] << "/" << TOTAL_DUELS
         << " duels or " << 100.0 * wins[2] / TOTAL_DUELS << "%" << endl;
  }

  if (aaronWinsByStrategy[0] > aaronWinsByStrategy[1]) {
    cout << endl << "Strategy 1 is better than strategy 2." << endl;
    cout << "Aaron should shoot at the most accurate shooter at the start." << endl;
  }
  else { 
    cout << endl << "Strategy 2 is better than strategy 1." << endl;
    cout << "Aaron should throw away his shot." << endl;
  }

  return 0;
}

bool atLeastTwoAlive(bool aAlive, bool bAlive, bool cAlive) {
  int num_living = 0;
  if (aAlive) num_living++;
  if (bAlive) num_living++;
  if (cAlive) num_living++;

  if (num_living >= 2) return true;
  return false;
}

void aaronShoots(bool& bAlive, bool& cAlive) {
  // random 0-2; 0 is a shot connected
  if (cAlive) {  // will always aim for the most accurate shooter, which is charlie
    // aims for c, and has a 1/3 chance of hitting c
    if (rand() % AARON_ODDS == 0) {
      cAlive = false;
    }
  }
  else if (bAlive) {
    // aims for b, and has a 1/3 chance of hitting b
    if (rand() % AARON_ODDS == 0) {
      bAlive = false;
    }
  }
}

void altAaronShoots(bool& bAlive, bool& cAlive, int timesGone) {
  if (timesGone == 0) return;      // intentional miss on first shot
  aaronShoots(bAlive, cAlive);
}

void bobShoots(bool& aAlive, bool& cAlive) {
  if (cAlive) {  // will always aim for the most accurate shooter, which is charlie
    // aims for c, and has a 1/2 chance of hitting c
    if (rand() % BOB_ODDS == 0) {
      cAlive = false;
    }
  }
  else if (aAlive) {
    // aims for a, and has a 1/2 chance of hitting a
    if (rand() % BOB_ODDS == 0) {
      aAlive = false;
    }
  }
}

void charlieShoots(bool& aAlive, bool& bAlive) {
  // always hits since CHARLIE_ODDS is 1
  if (bAlive) {  // will always shoot at the most accurate shooter, which is bob
    if (rand() % CHARLIE_ODDS == 0) {
      bAlive = false;
    }
  }
  else if (aAlive) {
    if (rand() % CHARLIE_ODDS == 0) {
      aAlive = false;
    }
  }
}

// Finally, implement the duel function
int duel(bool useAaronsAlt) {
  bool aaronAlive = true;
  bool bobAlive = true;
  bool charlieAlive = true;
  int timesAaronGone = 0;

  while (atLeastTwoAlive(aaronAlive, bobAlive, charlieAlive)) {
    if (aaronAlive) {
      if (useAaronsAlt) {
        altAaronShoots(bobAlive, charlieAlive, timesAaronGone);
        timesAaronGone++;
      }
      else {
        aaronShoots(bobAlive, charlieAlive);
      }
    }
    if (bobAlive) {
      bobShoots(aaronAlive, charlieAlive);
    }
    if (charlieAlive) {
      charlieShoots(aaronAlive, bobAlive);
    }
  }

  if (aaronAlive) return 1;
  else if (bobAlive) return 2;
  else return 3;
}

// Implement the test drivers
void testAtLeastTwoAlive() {
  cout << "Unit Testing 1: Function - atLeastTwoAlive()" << endl;
  
  cout << "\tCase 1: Aaron alive, Bob alive, Charlie alive" << endl;
  assert(atLeastTwoAlive(true, true, true) == true);
  cout << "\tCase passed" << endl;

  cout << "\tCase 2: Aaron dead, Bob alive, Charlie alive" << endl;
  assert(atLeastTwoAlive(false, true, true) == true);
  cout << "\tCase passed" << endl;

  cout << "\tCase 3: Aaron alive, Bob dead, Charlie alive" << endl;
  assert(atLeastTwoAlive(true, false, true) == true);
  cout << "\tCase passed" << endl;

  cout << "\tCase 4: Aaron alive, Bob alive, Charlie dead" << endl;
  assert(atLeastTwoAlive(true, true, false) == true);
  cout << "\tCase passed" << endl;

  cout << "\tCase 5: Aaron dead, Bob dead, Charlie alive" << endl;
  assert(atLeastTwoAlive(false, false, true) == false);
  cout << "\tCase passed" << endl;

  cout << "\tCase 6: Aaron dead, Bob alive, Charlie dead" << endl;
  assert(atLeastTwoAlive(false, true, false) == false);
  cout << "\tCase passed" << endl;

  cout << "\tCase 7: Aaron alive, Bob dead, Charlie dead" << endl;
  assert(atLeastTwoAlive(true, false, false) == false);
  cout << "\tCase passed" << endl;

  cout << "\tCase 8: Aaron dead, Bob dead, Charlie dead" << endl;
  assert(atLeastTwoAlive(false, false, false) == false);
  cout << "\tCase passed" << endl;
}

void testAaronShoots() {
  cout << "Unit Testing 2: Function aaronShoots (Strategy 1)(bAlive, cAlive)" << endl;

  bool bAlive = true, cAlive = true;
  cout << "\tCase 1: Bob alive, Charlie alive" << endl;
  cout << "\t\tAaron is shooting at Charlie" << endl;
  aaronShoots(bAlive, cAlive);
  if (cAlive) cout << "\t\tAaron misses." << endl;
  else cout << "\t\tCharlie is dead." << endl;
  assert(bAlive == true);    // Charlie should be targeted, so Bob is never hit
  cout << "\tCase passed" << endl;

  bAlive = false, cAlive = true;
  cout << "\tCase 2: Bob dead, Charlie alive" << endl;
  cout << "\t\tAaron is shooting at Charlie" << endl;
  aaronShoots(bAlive, cAlive);
  if (cAlive) cout << "\t\tAaron misses." << endl;
  else cout << "\t\tCharlie is dead." << endl;
  assert(bAlive == false);   // Bob stays dead
  cout << "\tCase passed" << endl;

  bAlive = true, cAlive = false;
  cout << "\tCase 3: Bob alive, Charlie dead" << endl;
  cout << "\t\tAaron is shooting at Bob" << endl;
  aaronShoots(bAlive, cAlive);
  if (bAlive) cout << "\t\tAaron misses." << endl;
  else cout << "\t\tBob is dead." << endl;
  assert(cAlive == false);   // Charlie stays dead
  cout << "\tCase passed" << endl;
}

void testAltAaronShoots() {
  cout << "Unit Testing 3: Function altAaronShoots (Strategy 2)(bAlive, cAlive, timesGone)" << endl;

  bool bAlive = true, cAlive = true;
  cout << "\tCase 1: Bob alive, Charlie alive, Aaron's first shot" << endl;
  cout << "\t\tAaron intentionally misses his first shot" << endl;
  altAaronShoots(bAlive, cAlive, 0);
  cout << "\t\tBoth Bob and Charlie are alive." << endl;
  assert(bAlive == true && cAlive == true);  // nobody can be hit
  cout << "\tCase passed" << endl;

  bAlive = true, cAlive = true;
  cout << "\tCase 2: Bob alive, Charlie alive, not Aaron's first shot" << endl;
  cout << "\t\tAaron is shooting at Charlie" << endl;
  altAaronShoots(bAlive, cAlive, 1);
  if (cAlive) cout << "\t\tAaron misses." << endl;
  else cout << "\t\tCharlie is dead." << endl;
  assert(bAlive == true);    // Charlie should be targeted, so Bob is never hit
  cout << "\tCase passed" << endl;

  bAlive = false, cAlive = true;
  cout << "\tCase 3: Bob dead, Charlie alive, not Aaron's first shot" << endl;
  cout << "\t\tAaron is shooting at Charlie" << endl;
  altAaronShoots(bAlive, cAlive, 1);
  if (cAlive) cout << "\t\tAaron misses." << endl;
  else cout << "\t\tCharlie is dead." << endl;
  assert(bAlive == false);   // Bob stays dead
  cout << "\tCase passed" << endl;

  bAlive = true, cAlive = false;
  cout << "\tCase 4: Bob alive, Charlie dead, not Aaron's first shot" << endl;
  cout << "\t\tAaron is shooting at Bob" << endl;
  altAaronShoots(bAlive, cAlive, 1);
  if (bAlive) cout << "\t\tAaron misses." << endl;
  else cout << "\t\tBob is dead." << endl;
  assert(cAlive == false);   // Charlie stays dead
  cout << "\tCase passed" << endl;
}

void testBobShoots() {
  cout << "Unit Testing 4: Function bobShoots(aAlive, cAlive)" << endl;

  bool aAlive = true, cAlive = true;
  cout << "\tCase 1: Aaron alive, Charlie alive" << endl;
  cout << "\t\tBob is shooting at Charlie" << endl;
  bobShoots(aAlive, cAlive);
  if (cAlive) cout << "\t\tBob misses." << endl;
  else cout << "\t\tCharlie is dead." << endl;
  assert(aAlive == true);    // Charlie should be targeted, so Aaron is never hit
  cout << "\tCase passed" << endl;

  aAlive = false, cAlive = true;
  cout << "\tCase 2: Aaron dead, Charlie alive" << endl;
  cout << "\t\tBob is shooting at Charlie" << endl;
  bobShoots(aAlive, cAlive);
  if (cAlive) cout << "\t\tBob misses." << endl;
  else cout << "\t\tCharlie is dead." << endl;
  assert(aAlive == false);   // Aaron stays dead
  cout << "\tCase passed" << endl;

  aAlive = true, cAlive = false;
  cout << "\tCase 3: Aaron alive, Charlie dead" << endl;
  cout << "\t\tBob is shooting at Aaron" << endl;
  bobShoots(aAlive, cAlive);
  if (aAlive) cout << "\t\tBob misses." << endl;
  else cout << "\t\tAaron is dead." << endl;
  assert(cAlive == false);   // Charlie stays dead
  cout << "\tCase passed" << endl;
}

void testCharlieShoots() {
  cout << "Unit Testing 5: Function charlieShoots(aAlive, bAlive)" << endl;

  bool aAlive = true, bAlive = true;
  cout << "\tCase 1: Aaron alive, Bob alive" << endl;
  cout << "\t\tCharlie is shooting at Bob" << endl;
  charlieShoots(aAlive, bAlive);
  cout << "\t\tBob is dead." << endl;
  assert(aAlive == true && bAlive == false);  // Charlie never misses
  cout << "\tCase passed" << endl;

  aAlive = false, bAlive = true;
  cout << "\tCase 2: Aaron dead, Bob alive" << endl;
  cout << "\t\tCharlie is shooting at Bob" << endl;
  charlieShoots(aAlive, bAlive);
  cout << "\t\tBob is dead." << endl;
  assert(bAlive == false);
  cout << "\tCase passed" << endl;

  aAlive = true, bAlive = false;
  cout << "\tCase 3: Aaron alive, Bob dead" << endl;
  cout << "\t\tCharlie is shooting at Aaron" << endl;
  charlieShoots(aAlive, bAlive);
  cout << "\t\tAaron is dead." << endl;
  assert(aAlive == false);
  cout << "\tCase passed" << endl;
}
