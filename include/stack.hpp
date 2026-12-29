#pragma once
#include<iostream>
#include "detail/node.hpp"
#include <stdexcept>

template <class T>
class stack
{
        struct Snode<T> *first;
        int iCount;

    public:
        stack();

        stack(const stack &obj);

        stack& operator=(const stack &obj);

        ~stack();

        void push(T iNo);

        T pop();

        T peek();

        void display();

        int count() const;

        bool search(T key);

        void generate_stack(const T Arr[], int iSize);

        void clear();

        T* to_array() const;
};

template <class T>
stack<T> :: stack()
{    
    first = nullptr;
    iCount = 0;
}

template <class T>
stack<T> :: stack(const stack &obj)
{
    first = nullptr;
    iCount = 0;
    T *Arr = nullptr;

    Arr = obj.to_array();

    generate_stack(Arr, obj.iCount);

    delete[] Arr;
}

template <class T>
stack<T>& stack<T> :: operator=(const stack &obj)
{
    if(this == &obj)
    {
        return *this;
    }

    T *Arr = nullptr;

    clear();

    Arr = obj.to_array();

    generate_stack(Arr, obj.iCount);

    delete[] Arr;

    return *this;
}

template <class T>
stack<T> :: ~stack()
{
    clear();
}

template <class T>
void stack<T> :: push(T iNo)
{
    struct Snode<T> *newn = nullptr;

    newn = new Snode<T>();

    newn->data = iNo;
    newn->next = nullptr;

    newn->next = first;
    first = newn;

    iCount++;
}

template <class T>
T stack<T> :: pop()
{
    struct Snode<T> *temp = nullptr;

    if(first == nullptr)
    {
        throw std::underflow_error("Stack is empty");
    }
    else
    {
        T iRet = first->data;

        temp = first;
        first = first -> next;
        delete temp;

        iCount--;

        return iRet;
    }
}

template <class T>
T stack<T> :: peek()
{
    if(first == nullptr)
    {
        throw std::underflow_error("Stack is empty");
    }

    return first->data;
}

template <class T>
void stack<T> :: display()
{
    struct Snode<T> *temp = nullptr;

    temp = first;

    std::cout<<"Element of the stack are: \n";

    while(temp != nullptr)
    {
        std::cout<<"| "<<temp->data<<" |\n";
        temp=temp->next;
    }

    std::cout<<"-----\n";
}

template <class T>
int stack<T> :: count() const
{
    return iCount;
}

template <class T>
bool stack<T> :: search(T key)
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
void stack<T> :: generate_stack(const T Arr[], int iSize)
{
    if(iSize <= 0)
    {
        return;
    }

    if(Arr == nullptr)
    {
        throw std::invalid_argument("Invalid Array Pointer");
    }

    if(first != nullptr)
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
}

template <class T>
void stack<T> :: clear()
{
    struct Snode<T> *temp = first;

    while(temp != nullptr)
    {
        first = first->next;

        delete temp;

        temp = first;
    }

    iCount = 0;
}

template <class T>
T* stack<T> :: to_array() const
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
