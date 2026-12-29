#include <cassert>
#include <iostream>
#include <stdexcept>
#include <string>

#include "mystl.hpp"

void test_singly_ll()
{
    singly_ll<int> ll;
    assert(ll.count() == 0);
    assert(ll.to_array() == nullptr);

    ll.insert_first(20);
    ll.insert_first(10);
    ll.insert_last(40);
    ll.insert_at_pos(30, 3);
    assert(ll.count() == 4);
    assert(ll.search(30) && !ll.search(99));
    assert(ll.count_freq(20) == 1);

    ll.reverse_ll();
    int* arr = ll.to_array();
    assert(arr[0] == 40 && arr[1] == 30 && arr[2] == 20 && arr[3] == 10);
    delete[] arr;

    // Copy constructor & assignment operator
    singly_ll<int> copy(ll);
    singly_ll<int> assigned;
    assigned = ll;
    copy.delete_first();
    assert(ll.count() == 4 && copy.count() == 3 && assigned.count() == 4);

    // Self-assignment & empty copy
    ll = ll;
    singly_ll<int> empty;
    singly_ll<int> empty_copy(empty);
    assert(ll.count() == 4 && empty_copy.count() == 0);

    // generate_ll & clear
    const int data[] = {5, 6, 5};
    ll.generate_ll(data, 3);
    assert(ll.count() == 3 && ll.count_freq(5) == 2);
    ll.clear();
    assert(ll.count() == 0);
}

void test_doubly_ll()
{
    doubly_ll<int> ll;
    ll.insert_first(20);
    ll.insert_first(10);
    ll.insert_last(40);
    ll.insert_at_pos(30, 3);
    assert(ll.count() == 4);
    assert(ll.search(20) && !ll.search(99));

    doubly_ll<int> copy(ll);
    copy.delete_at_pos(2);
    copy.delete_last();
    assert(ll.count() == 4 && copy.count() == 2);

    int* arr = copy.to_array();
    assert(arr[0] == 10 && arr[1] == 30);
    delete[] arr;

    doubly_ll<std::string> words;
    words.insert_last("alpha");
    words.insert_last("beta");
    assert(words.count() == 2 && words.search("beta"));
}

void test_singly_cl()
{
    singly_cl<int> cl;
    cl.insert_first(20);
    cl.insert_first(10);
    cl.insert_last(30);
    cl.insert_at_pos(25, 3);
    assert(cl.count() == 4 && cl.search(25));

    // Empty copy safety
    singly_cl<int> empty;
    singly_cl<int> empty_copy(empty);
    assert(empty_copy.count() == 0 && empty_copy.to_array() == nullptr);

    singly_cl<int> assigned;
    assigned = cl;
    assigned.delete_first();
    assigned.delete_last();
    assert(cl.count() == 4 && assigned.count() == 2);

    int* arr = assigned.to_array();
    assert(arr[0] == 20 && arr[1] == 25);
    delete[] arr;
}

void test_doubly_cl()
{
    doubly_cl<int> cl;
    cl.insert_first(20);
    cl.insert_first(10);
    cl.insert_last(30);
    cl.insert_at_pos(25, 3);
    assert(cl.count() == 4 && cl.count_freq(25) == 1);

    doubly_cl<int> copy(cl);
    copy.delete_last();
    copy.delete_first();
    assert(cl.count() == 4 && copy.count() == 2);

    int* arr = copy.to_array();
    assert(arr[0] == 20 && arr[1] == 25);
    delete[] arr;

    const int data[] = {1, 2, 1, 3};
    cl.generate_ll(data, 4);
    assert(cl.count() == 4 && cl.count_freq(1) == 2);
}

void test_stack()
{
    stack<int> st;
    bool threw = false;
    try { (void)st.pop(); } catch (const std::underflow_error&) { threw = true; }
    assert(threw);

    // -1 must work as a normal value
    st.push(-1);
    assert(st.peek() == -1 && st.pop() == -1 && st.count() == 0);

    st.push(10);
    st.push(20);
    st.push(30);

    // Copy must preserve LIFO order
    stack<int> copy(st);
    assert(copy.pop() == 30 && copy.pop() == 20 && copy.pop() == 10);
    assert(st.count() == 3 && st.search(20));

    stack<std::string> words;
    words.push("first");
    words.push("second");
    assert(words.peek() == "second" && words.pop() == "second");
}

void test_queue()
{
    queue<int> q;
    bool threw_dq = false, threw_fr = false, threw_rr = false;
    try { (void)q.dequeue(); } catch (const std::underflow_error&) { threw_dq = true; }
    try { (void)q.front(); } catch (const std::underflow_error&) { threw_fr = true; }
    try { (void)q.rear(); } catch (const std::underflow_error&) { threw_rr = true; }
    assert(threw_dq && threw_fr && threw_rr);

    // -1 must work as a normal value + drain/re-enqueue check
    q.enqueue(-1);
    assert(q.front() == -1 && q.rear() == -1 && q.dequeue() == -1 && q.count() == 0);

    q.enqueue(10);
    q.enqueue(20);
    q.enqueue(30);
    queue<int> copy(q);
    assert(copy.dequeue() == 10 && copy.dequeue() == 20 && copy.dequeue() == 30);

    // Overwrite non-empty queue
    const int data[] = {7, 8, 9};
    q.generate_queue(data, 3);
    assert(q.count() == 3 && q.front() == 7 && q.rear() == 9);
}

int main()
{
    test_singly_ll();
    test_doubly_ll();
    test_singly_cl();
    test_doubly_cl();
    test_stack();
    test_queue();

    std::cout << "All mystl tests passed.\n";
    return 0;
}
