//* A small program that tests thoroughly our simplified list v 2026 *
#include "list.h"
#include <iostream>
using namespace std;

#ifdef _MSC_VER
// Microsoft compiler specific memory leak detection tool
#include <crtdbg.h>
#endif

// this function prints contents of a list without duplicating
template <typename D> void PRINTREF(const list<D>& c) {
    cout << "L: ";
    typename list<D>::const_iterator it;
    for (it = c.begin(); it != c.end(); ++it)
        cout << " " << *it;
    cout << endl;
}

// this function prints contents of a list in reverse without duplicating
template <typename D> void PRINTREV(const list<D>& c) {
    cout << "L: ";
    typename list<D>::const_reverse_iterator it;
    for (it = c.rbegin(); it != c.rend(); ++it)
        cout << " " << *it;
    cout << endl;
}

// this function prints contents of a copy of the actual list
template <typename D> void PRINTVAL(list<D> c) {
    cout << "L: ";
    typename list<D>::iterator it;
    for (it = c.begin(); it != c.end(); ++it)
        cout << " " << *it;
    cout << endl;
}


int main() {
    {
        list<int>                           L, C;
        list<int>::iterator                 fIT;
        list<int>::const_iterator           cfIT;
        list<int>::reverse_iterator         rIT;
        list<int>::const_reverse_iterator   crIT;
        int                                 i;

        bool checkSize = true;
        {
            cout << "Testing size..." << endl;
            size_t cntA = 0, cntB = 0;
            list<int> A, B;
            if (A.size() != cntA || B.size() != cntB) {
                checkSize = false;  cout << "Initial size value failed" << endl;
            }
            for (i = 0; i < 5; i++) { A.push_front(i); cntA++; }
            if (A.size() != cntA || B.size() != cntB) checkSize = false;
            for (i = 0; i < 10; i++) { B.push_front(i); cntB++; }
            if (A.size() != cntA || B.size() != cntB) checkSize = false;
            A.clear(); cntA = 0;
            if (A.size() != cntA || B.size() != cntB) checkSize = false;
            if (checkSize) cout << "Initial list::size() test passed" << endl;
            else  cout << "Initial list::size() test failed, no more size tests will be performed" << endl;
        }
        cout << "Done, verify the results" << endl << endl;


        cout << "Testing push_back and push_front..." << endl;
        for (i = 0; i < 5; i++) {
            L.push_back(i); // <-- THIS IS A HW FEATURE
            L.push_front(i);
        }
        cout << "Each PRINT will also test ++const_iterator..." << endl;
        PRINTREF(L);
        cout << "Done, verify the results" << endl << endl;

        cout << "Testing size... " << L.size() << " - Done, check if correct" << endl;
        if (L.size() == 0 || L.size() == (size_t)-1) {
            checkSize = false;
            cout << "size() failed" << endl;
        }
        cout << endl;


        cout << "Testing the copy constructor - passing..." << endl;
        PRINTVAL(L);  // <-- THIS IS A HW FEATURE
        cout << "The result above should look like this..." << endl;
        PRINTREF(L);
        cout << "Done, verify the results" << endl << endl;


        cout << "Testing pop_back and pop_front..." << endl;
        for (i = 0; i < 2; i++) {
            L.pop_back(); // <-- THIS IS A HW FEATURE
            L.pop_front();
        }
        PRINTREF(L);
        cout << "Done, verify the results" << endl << endl;

        if (checkSize) cout << "Testing size... " << L.size() << " - Done, check if correct" << endl << endl;


        cout << "Testing insert at the begin, inside and at the end..." << endl;
        i = -1; L.insert(L.begin(), i);
        fIT = L.begin(); ++fIT; i = -2; L.insert(fIT, i);
        i = -3; L.insert(L.end(), i);
        PRINTREF(L);
        cout << "Done, verify the results" << endl << endl;


        cout << "Testing erase..." << endl;
        fIT = L.begin(); ++fIT; L.erase(fIT);
        PRINTREF(L);
        cout << "Done, verify the results" << endl << endl;


        cout << "Testing ++const_reverse_iterator..." << endl;
        PRINTREV(L);
        cout << "Done, verify the results" << endl << endl;


        cout << "Testing removing until empty..." << endl;
        while (!L.empty()) L.pop_front();
        PRINTREF(L);
        cout << "Done, verify the results" << endl << endl;


        if (checkSize) cout << "Testing size... " << L.size() << " - Done, check if correct" << endl << endl;
        if (L.size() != 0) {
            checkSize = false;
            cout << "size() failed" << endl;
        }
        cout << endl;


        cout << "Regenerating the list for more tests..." << endl;
        for (i = 1; i <= 10; i++) {
            L.push_front(i);
        }
        PRINTREF(L);


        cout << "Testing front, back, *begin() and *rbegin()" << endl;
        cout << "Testing We will print the 1st and last positions" << endl;
        cout << L.front() << " " << L.back() << endl; // <-- THIS IS A HW FEATURE
        if (L.front() != *L.begin() || L.front() != *L.cbegin()) cout << "test failed" << endl; else cout << "front vs. *begin passed" << endl;
        if (L.back() != *L.rbegin() || L.back() != *L.crbegin()) cout << "test failed" << endl; else cout << "back vs. *rbegin passed" << endl;
        cout << "Done, verify the results" << endl << endl;


        cout << "Testing iterator ++ and -- ..." << endl;
        cout << "Testing pre ++/-- We will print positions: 1st 2st 2nd 3rd 2nd and 2nd ..." << endl;
        fIT = L.begin();
        cout << " " << *fIT;
        cfIT = ++fIT; cout << " " << *cfIT << " " << *fIT;
        cfIT = ++fIT; cout << " " << *fIT;
        cfIT = --fIT; cout << " " << *cfIT << " " << *fIT; // <-- THIS IS A HW FEATURE
        cout << endl;
        cout << "Testing post ++/-- We will print positions: 1st 1st 2nd 3rd 3rd and 2nd ..." << endl;
        fIT = L.begin();
        cout << " " << *fIT;
        cfIT = fIT++; cout << " " << *cfIT << " " << *fIT;
        cfIT = fIT++; cout << " " << *fIT;
        cfIT = fIT--; cout << " " << *cfIT << " " << *fIT; // <-- THIS IS A HW FEATURE
        cout << endl;
        cout << "Done, verify the results" << endl << endl;


        cout << "More tests of forward ++ and -- ..." << endl;
        fIT = L.begin();
        ++fIT; fIT++; --fIT; fIT--; // <-- THIS IS A HW FEATURE
        if (fIT != L.begin()) cout << "test failed" << endl; else cout << "++S S++ --S S-- passed" << endl;
        fIT = L.begin();
        fIT = fIT++;
        if (fIT != L.begin()) cout << "test failed" << endl; else cout << "S = S++ passed" << endl;
        fIT = fIT--; // <-- THIS IS A HW FEATURE
        if (fIT != L.begin()) cout << "test failed" << endl; else cout << "S = S-- passed" << endl;
        cfIT = L.begin();
        ++cfIT; cfIT++; --cfIT; cfIT--; // <-- THIS IS A HW FEATURE
        if (cfIT != L.begin()) cout << "test failed" << endl; else cout << "++S S++ --S S-- passed" << endl;
        cfIT = L.begin(); cfIT = cfIT++;
        if (cfIT != L.begin()) cout << "test failed" << endl; else cout << "T = T++ passed" << endl;
        cfIT = cfIT--; // <-- THIS IS A HW FEATURE
        if (cfIT != L.begin()) cout << "test failed" << endl; else cout << "T = T-- passed" << endl;
        cout << "Done, verify the results" << endl << endl;


        cout << "Testing reverse iterator ++ and -- ..." << endl;
        cout << "Testing pre ++/-- We will print positions from the back: 1st 2st 2nd 3rd 2nd and 2nd ..." << endl;
        rIT = L.rbegin();
        cout << " " << *rIT;
        crIT = ++rIT; cout << " " << *crIT << " " << *rIT;
        crIT = ++rIT; cout << " " << *rIT;
        crIT = --rIT; cout << " " << *crIT << " " << *rIT;
        cout << endl;
        cout << "Testing post ++/-- We will print positions: 1st 1st 2nd 3rd 3rd and 2nd ..." << endl;
        rIT = L.rbegin();
        cout << " " << *rIT;
        crIT = rIT++; cout << " " << *crIT << " " << *rIT;
        crIT = rIT++; cout << " " << *rIT;
        crIT = rIT--; cout << " " << *crIT << " " << *rIT; // <-- THIS IS A HW FEATURE
        cout << endl;
        cout << "Done, verify the results" << endl << endl;


        cout << "More tests of reverse ++ and -- ..." << endl;
        rIT = L.rbegin();
        ++rIT; rIT++; --rIT; rIT--; // <-- THIS IS A HW FEATURE
        if (rIT != L.rbegin()) cout << "test failed" << endl; else cout << "++R R++ --R R-- passed" << endl;
        rIT = L.rbegin();
        rIT = rIT++;
        if (rIT != L.rbegin()) cout << "test failed" << endl; else cout << "R = R++ passed" << endl;
        rIT = rIT--; // <-- THIS IS A HW FEATURE
        if (rIT != L.rbegin()) cout << "test failed" << endl; else cout << "R = R-- passed" << endl;
        crIT = L.rbegin();
        ++crIT; crIT++; --crIT; crIT--; // <-- THIS IS A HW FEATURE
        if (crIT != L.rbegin()) cout << "test failed" << endl; else cout << "++R R++ --R R-- passed" << endl;
        crIT = L.rbegin(); crIT = crIT++;
        if (crIT != L.rbegin()) cout << "test failed" << endl; else cout << "U = U++ passed" << endl;
        crIT = crIT--; // <-- THIS IS A HW FEATURE
        if (crIT != L.rbegin()) cout << "test failed" << endl; else cout << "U = U-- passed" << endl;
        cout << "Done, verify the results" << endl << endl;


        cout << "Testing base() for reverse iterator..." << endl;
        rIT = L.rbegin();
        fIT = rIT.base();
        if (*fIT != *rIT) cout << "base pointer test failed" << endl; else cout << "base() passed" << endl;
        if (*fIT != L.back()) cout << "base vs. back test failed" << endl; else cout << "base() passed" << endl;
        cout << "Done, verify the results" << endl << endl;


        cout << "Testing base() for const reverse iterator..." << endl;
        crIT = L.crbegin();
        cfIT = crIT.base();
        if (*cfIT != *crIT) cout << "base pointer test failed" << endl; else cout << "base() passed" << endl;
        if (*cfIT != L.back()) cout << "base vs. back test failed" << endl; else cout << "base() passed" << endl;
        cout << "Done, verify the results" << endl << endl;


        cout << "Creating another list for insert collection test..." << endl;
        for (i = 1; i <= 3; i++) {
            C.push_front(i);
        }
        PRINTREF(L);
        cout << "Testing insert collection at the second position ..." << endl;
        fIT = L.begin(); fIT++;
        L.insert(fIT, C.begin(), C.end());
        PRINTREF(L);
        cout << "Done, verify the results" << endl << endl;


        cout << "Testing size... " << L.size() << " - Done, check if correct" << endl << endl;
        if (L.size() == C.size()) {
            checkSize = false;
            cout << "The size may not work correctly, inspect code!" << endl;
        }

        if (!checkSize) cout << "list::size() test failed for sure" << endl;

        // Testing disabling assignment operator ...
        // C=L; // <-- THIS IS A HW FEATURE - should not compile and/or cause linking error
        // if you do not disable or implement it the program crashes at the end when destructors are called

    }

#ifdef _MSC_VER
    if (_CrtDumpMemoryLeaks())
        cerr << "Memory leaks occurred!" << endl;
    else    cerr << "No memory leaks detected!" << endl;
#else
    cerr << "Memory leaks detection unavailable!" << endl;
#endif

    cout << "Tests ended without apparent abnormal program termination" << endl;
    return(0);
}


