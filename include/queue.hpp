#pragma once
#include<iostream>
#include "detail/node.hpp"
#include <stdexcept>

template <class T>
class queue
{
    struct Snode<T> *first;
    struct Snode<T> *last;
    int iCount;

    public:
        queue();

        queue(const queue &obj);

        queue& operator=(const queue &obj);

        ~queue();

        void enqueue(T iNo);

        T dequeue();

        T front();

        T rear();

        void display();

        int count() const;

        bool search(T key);

        void generate_queue(const T Arr[], int iSize);

        void clear();

        T* to_array() const;
};

template <class T>
queue<T> :: queue()
{    
    first = nullptr;
    last = nullptr;
    iCount = 0;
}

template <class T>
queue<T> :: queue(const queue &obj)
{
    first = nullptr;
    last = nullptr;
    iCount = 0;
    T *Arr = nullptr;

    Arr = obj.to_array();

    generate_queue(Arr, obj.iCount);

    delete[] Arr;
}

template <class T>
queue<T>& queue<T> :: operator=(const queue &obj)
{
    if(this == &obj)
    {
        return *this;
    }

    T *Arr = nullptr;

    clear();

    Arr = obj.to_array();

    generate_queue(Arr, obj.iCount);

    delete[] Arr;

    return *this;
}

template <class T>
queue<T> :: ~queue()
{
    clear();
}

template <class T>
void queue<T> :: enqueue(T iNo)
{
    struct Snode<T> *newn = nullptr;

    newn = new Snode<T>();

    newn->data = iNo;
    newn->next = nullptr;

    if(first == nullptr && last == nullptr)
    {
        first = newn;
        last = newn;
    }
    else
    {
        last->next = newn;
        last = newn;
    }

    iCount++;
}

template <class T>
T queue<T> :: dequeue()
{
    struct Snode<T> *temp = nullptr;

    if(first == nullptr && last == nullptr)
    {
        throw std::underflow_error("Queue is empty");
    }
    else
    {
        T iRet = first->data;

        temp = first;
        first = first -> next;

        if(first == nullptr)
        {
            last = nullptr;
        }

        delete temp;

        iCount--;

        return iRet;
    }
}

template <class T>
T queue<T> :: front()
{
    if(first == nullptr)
    {
        throw std::underflow_error("Queue is Empty!");
    }

    return first->data;
}

template <class T>
T queue<T> :: rear()
{
    if(first == nullptr && last == nullptr)
    {
        throw std::underflow_error("Queue is Empty!");
    }

    return last->data;
}

template <class T>
void queue<T> :: display()
{
    struct Snode<T> *temp = nullptr;

    temp = first;

    while(temp != nullptr)
    {
        std::cout<<temp->data<<"\n";
        temp = temp->next;
    }

    std::cout<<std::endl;
}

template <class T>
int queue<T> :: count() const
{
    return iCount;
}

template <class T>
bool queue<T> :: search(T key)
{
    struct Snode<T> *temp = nullptr;
    bool bFlag = false; 

    temp = first;

    while(temp != nullptr)
    {
        if(temp->data == key)
        {
            bFlag = true;
            break;
        }

        temp = temp->next;
    }

    return bFlag;
}

template <class T>
void queue<T> :: generate_queue(const T Arr[], int iSize)
{
    if(iSize <= 0)
    {
        return;
    }

    if(Arr == nullptr)
    {
        throw std::invalid_argument("Invalid Array Pointer");
    }

    if(first != nullptr && last != nullptr)
    {
        clear();
    }

    struct Snode<T> *temp = nullptr;
    struct Snode<T> *newn = nullptr;
    int iCnt = 0;

    newn = new Snode<T>();

    newn->next = nullptr;
    newn->data = Arr[0];

    first = newn;
    iCount++;

    if(iSize > 1)
    {
        for(iCnt = 1; iCnt < iSize; iCnt++)
        {
            temp = new Snode<T>();

            temp->next = nullptr;
            temp->data = Arr[iCnt];

            newn->next = temp;
            newn = temp;

            iCount++;
        }
    }

    last = newn;
}

template <class T>
void queue<T> :: clear()
{
    struct Snode<T> *temp = first;

    while(temp != nullptr)
    {
        first = first->next;

        delete temp;

        temp = first;
    }

    last = nullptr;
    iCount = 0;
}

template <class T>
T* queue<T> :: to_array() const
{
    if(first == nullptr)
    {
        return nullptr;
    }

    T *Arr =nullptr;
    struct Snode<T> *temp = nullptr;
    int iCnt = 0;

    Arr = new T[iCount];
    temp = first;

    while(temp != nullptr)
    {
        Arr[iCnt] = temp->data;
        temp = temp->next;

        iCnt++;
    }

    return Arr;
}
