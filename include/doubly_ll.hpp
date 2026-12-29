#pragma once
#include<iostream>
#include <stdexcept>
#include "detail/node.hpp"

template <class T>
class doubly_ll
{
        struct Dnode<T> *first;
        int iCount;

    public: 
        doubly_ll();
        doubly_ll(const doubly_ll &obj);
        doubly_ll& operator=(const doubly_ll &obj);
        ~doubly_ll();
        void insert_first(T iNo);
        void insert_last(T iNo);
        void insert_at_pos(T iNo, int iPos);
        void delete_first();
        void delete_last();
        void delete_at_pos(int iPos);
        void display();
        void reverse_display();
        int count() const;
        bool search(T key);
        int count_freq(T key);
        void generate_ll(const T Arr[], int iSize);
        void clear();
        T* to_array() const;
};

template <class T>
doubly_ll<T> :: doubly_ll()
{
    first = nullptr;
    iCount = 0;
}

template <class T>
doubly_ll<T>:: doubly_ll(const doubly_ll &obj)
{
    first = nullptr;
    iCount = 0;
    T *Arr = nullptr;
    
    Arr = obj.to_array();

    generate_ll(Arr, obj.iCount);

    delete[] Arr;
}

template <class T>
doubly_ll<T>& doubly_ll<T> :: operator=(const doubly_ll &obj)
{
    if(this == &obj)
    {
        return *this;
    }

    T *Arr = nullptr;

    clear();

    Arr = obj.to_array();

    generate_ll(Arr, obj.iCount);

    delete[] Arr;

    return *this;
}

template <class T>
doubly_ll<T> :: ~doubly_ll()
{
    clear();
}

template <class T>
void doubly_ll<T> :: insert_first(T iNo)
{
    struct Dnode<T> *newn = nullptr;

    newn= new Dnode<T>();
    
    newn->next = nullptr;
    newn->prev = nullptr;
    newn->data = iNo;

    newn->next = first;

    if(first != nullptr)
    {
        first->prev = newn;
    }

    first = newn;
    
    iCount++;
}

template <class T>
void doubly_ll<T> :: insert_last(T iNo)
{
    struct Dnode<T> *newn = nullptr;
    struct Dnode<T> *temp = nullptr;

    newn= new Dnode<T>();
    
    newn->next = nullptr;
    newn->prev = nullptr;
    newn->data = iNo;

    if(first == nullptr)
    {
        first = newn;
    }
    else
    {
        temp = first;

        while(temp->next!=nullptr)
        {
            temp=temp->next;
        }

        temp->next = newn;
        newn->prev = temp;
    }

    iCount++;
}

template <class T>
void doubly_ll<T> :: insert_at_pos(T iNo, int iPos)
{
    struct Dnode<T> *newn = nullptr;
    struct Dnode<T> *temp = nullptr;
    int iCnt = 0;

    if(iPos<1 || iPos>iCount+1)
    {
        std::cout<<("Invalid Position!\n");
        return;
    }

    if(iPos == 1)
    {
        insert_first(iNo);
    }
    else if(iPos == iCount+1)
    {
        insert_last(iNo);
    }
    else
    {
        newn = new Dnode<T>();
        
        newn->next = nullptr;
        newn->prev = nullptr;
        newn->data = iNo;
        
        temp = first;

        for(iCnt = 1; iCnt < iPos-1; iCnt++)
        {
            temp=temp->next;
        }

        newn->next=temp->next;
        temp->next->prev=newn;
        newn->prev=temp;
        temp->next=newn;

        iCount++;
    }
}

template <class T>
void doubly_ll<T> :: delete_first()
{
    if(first == nullptr)
    {
        return;
    }
    else if(first->next==nullptr)
    {
        delete first;
        first=nullptr;
    }
    else
    {
        first = first->next;
        delete first->prev;
        first->prev = nullptr;
    }

    iCount--;
}

template <class T>
void doubly_ll<T> :: delete_last()
{
    struct Dnode<T> *temp = nullptr;

    if(first == nullptr)
    {
        return;
    }
    else if(first->next==nullptr)
    {
        delete first;
        first=nullptr;
    }
    else
    {
        temp = first;

        while(temp->next->next!=nullptr)
        {
            temp = temp->next;
        }

        delete temp->next;
        temp->next = nullptr;
    }

    iCount--;
}

template <class T>
void doubly_ll<T> :: delete_at_pos(int iPos)
{
    struct Dnode<T> *temp = nullptr;
    int iCnt = 0;

    if(iPos<1 || iPos>iCount)
    {
        std::cout<<("Invalid Position!\n");
        return;
    }

    if(iPos == 1)
    {
        delete_first();
    }
    else if(iPos == iCount)
    {
        delete_last();
    }
    else
    {
        temp = first;

        for(iCnt = 1; iCnt < iPos-1; iCnt++)
        {
            temp=temp->next;
        }

        temp->next= temp->next->next;
        delete temp->next->prev;
        temp->next->prev=temp;

        iCount--;
    }
}

template <class T>
void doubly_ll<T> :: display()
{
    struct Dnode<T> *temp = nullptr;

    temp = first;

    std::cout<<"NULL <=> ";

    while(temp!= nullptr)
    {
        std::cout<<"| "<<temp->data<<" | <=> ";
        temp=temp->next;
    }

    std::cout<<"NULL\n"; 
}

template <class T>
void doubly_ll<T> :: reverse_display()
{
    if(first == nullptr)
    {
        std::cout<<"Linked List is Empty!\n";
        return;
    }

    struct Dnode<T> *temp = nullptr;

    temp = first;

    while(temp->next != nullptr)
    {
        temp = temp -> next;
    }

    std::cout<<"Reverse Elements are :\n";

    std::cout<<"NULL <=> ";

    while(temp != nullptr)
    {
        std::cout<<"| "<<temp->data<<" | <=> ";
        temp = temp->prev;
    }

    std::cout<<"NULL\n";
}

template <class T>
int doubly_ll<T> :: count() const
{
    return iCount;
}

template <class T>
bool doubly_ll<T> :: search(T key)
{
    struct Dnode<T> *temp = nullptr;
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
int doubly_ll<T> :: count_freq(T key)
{
    struct Dnode<T> *temp = nullptr;
    int iFreq = 0; 

    temp = first;

    while(temp != nullptr)
    {
        if(temp->data == key)
        {
            iFreq++;
        }

        temp = temp->next;
    }

    return iFreq;
}

template <class T>
void doubly_ll<T> :: generate_ll(const T Arr[], int iSize)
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

    struct Dnode<T> *temp = nullptr;
    struct Dnode<T> *newn = nullptr;
    int iCnt = 0;

    newn = new Dnode<T>();

    newn->next = nullptr;
    newn->prev = nullptr;
    newn->data = Arr[0];

    first = newn;
    iCount++;

    if(iSize > 1)
    {
        for(iCnt = 1; iCnt < iSize; iCnt++)
        {
            temp = new Dnode<T>();

            temp->next = nullptr;
            temp->prev = newn;
            temp->data = Arr[iCnt];

            newn->next = temp;
            newn = temp;

            iCount++;
        }
    }
}

template <class T>
void doubly_ll<T> :: clear()
{
    struct Dnode<T> *temp = first;

    while(temp != nullptr)
    {
        first = first->next;

        delete temp;

        temp = first;
    }

    iCount = 0;
}

template <class T>
T* doubly_ll<T> :: to_array() const
{
    if(first == nullptr)
    {
        return nullptr;
    }

    T *Arr =nullptr;
    struct Dnode<T> *temp = nullptr;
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