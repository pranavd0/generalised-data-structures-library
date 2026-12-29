#include <iostream>
#include <string>

#include "mystl.hpp"

int main()
{
    std::cout << "=== singly_ll<int> ===\n";
    singly_ll<int> sll;
    sll.insert_last(10);
    sll.insert_last(20);
    sll.insert_last(30);
    sll.reverse_ll();
    sll.display();

    std::cout << "\n=== doubly_ll<int> ===\n";
    doubly_ll<int> dll;
    dll.insert_first(20);
    dll.insert_first(10);
    dll.insert_last(30);
    dll.display();
    dll.reverse_display();

    std::cout << "\n=== singly_cl<int> ===\n";
    singly_cl<int> scl;
    const int arr[] = {1, 2, 3};
    scl.generate_ll(arr, 3);
    scl.display();

    std::cout << "\n=== doubly_cl<int> ===\n";
    doubly_cl<int> dcl;
    dcl.generate_ll(arr, 3);
    dcl.display();

    std::cout << "\n=== stack<std::string> ===\n";
    stack<std::string> st;
    st.push("first");
    st.push("second");
    st.display();
    std::cout << "Popped: " << st.pop() << "\n";

    std::cout << "\n=== queue<int> ===\n";
    queue<int> q;
    q.enqueue(100);
    q.enqueue(200);
    q.enqueue(300);
    std::cout << "Front: " << q.front() << ", Rear: " << q.rear() << "\n";
    q.display();

    return 0;
}
