#include "../includes/User.h"
#include<iostream>
using namespace std;

int main(){

    User u1(101, "Alice");
    User u2(102, "Bob");

    u1.issueBook(1);
    u1.issueBook(2);
    u1.issueBook(1); // duplicate test

    u2.issueBook(3);
    u2.returnBook(4); // invalid test

    u1.displayUser();
    u2.displayUser();

    return 0;

}