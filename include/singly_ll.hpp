#pragma once
#include<iostream>
#include <stdexcept>
#include "detail/node.hpp"

template <class T>
class singly_ll
{
    struct Snode<T> * first;
    int iCount;
    
    public:
        singly_ll();
        singly_ll(const singly_ll &obj);
        singly_ll& operator=(const singly_ll &obj);
        ~singly_ll();
        void insert_first(T iNo);
        void insert_last(T iNo);
        void insert_at_pos(T iNo, int iPos);
        void delete_first();
        void delete_last();
        void delete_at_pos(int iPos);
        void display();
        int count() const;
        void reverse_ll();
        bool search(T key);
        int count_freq(T key);
        void generate_ll(const T Arr[], int iSize);
        void clear();
        T* to_array() const;
};

template <class T>
singly_ll<T> :: singly_ll()
{            
    first = nullptr;
    iCount = 0;
}

template <class T>
singly_ll<T>:: singly_ll(const singly_ll &obj)
{
    first = nullptr;
    iCount = 0;

    T *Arr = nullptr;

    Arr = obj.to_array();

    generate_ll(Arr, obj.iCount);

    delete[] Arr;
}

template <class T>
singly_ll<T>& singly_ll<T>::operator=(const singly_ll &obj)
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
singly_ll<T> :: ~singly_ll()
{
    clear();
}

template <class T>
void singly_ll<T> :: insert_first(T iNo)
{
    struct Snode<T> * newn = nullptr;

    newn = new Snode<T>();

    newn->data = iNo;
    newn->next = nullptr;

    newn->next = first;

    first = newn;
    
    iCount++;
}

template <class T>
void singly_ll<T> :: insert_last(T iNo)
{
    struct Snode<T> * newn = nullptr;
    struct Snode<T> * temp = nullptr;

    newn = new Snode<T>();

    newn->data = iNo;
    newn->next = nullptr;

    if(first == nullptr)
    {
        first = newn;
    }
    else
    {
        temp = first;

        while(temp ->next != nullptr)
        {
            temp = temp -> next;
        }

        temp->next = newn;
    }
    iCount++;            
}

template <class T>
void singly_ll<T> :: insert_at_pos(T iNo, int iPos)
{
    struct Snode<T> * newn = nullptr;
    struct Snode<T> * temp = nullptr;
    int iCnt = 0;

    if((iPos < 1) || (iPos > iCount+1))
    {
        std::cout<<"Invalid position\n";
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
        temp = first;

        newn = new Snode<T>();
        
        newn->data = iNo;
        newn->next = nullptr;

        for(iCnt = 1; iCnt < iPos -1; iCnt++)
        {
            temp = temp->next;
        }

        newn->next = temp->next;
        temp->next = newn;

        iCount++;
    }
}

template <class T>
void singly_ll<T> :: delete_first()
{
    struct Snode<T> * toDel = nullptr;

    if(first == nullptr)                   
    {
        return;
    }
    else if(first -> next == nullptr)      
    {
        delete first;
        first = nullptr;
    }
    else                                
    {
        toDel = first;

        first = first -> next;
        delete toDel;
    }

    iCount--;
}

template <class T>
void singly_ll<T> :: delete_last()
{
    struct Snode<T> * temp = nullptr;

    if(first == nullptr)
    {
        return;
    }
    else if(first -> next == nullptr)      
    {
        delete first;
        first = nullptr;
    }
    else                                
    {
        temp = first;
        
        while(temp->next->next != nullptr)
        {
            temp = temp ->next;
        }

        delete temp->next;

        temp ->next = nullptr;
    }

    iCount--;            
}

template <class T>
void singly_ll<T> :: delete_at_pos(int iPos)
{
    struct Snode<T> * temp = nullptr;
    struct Snode<T> * toDel = nullptr;
    int iCnt = 0;

    if((iPos < 1) || (iPos > iCount))
    {
        std::cout<<"Invalid position\n";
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

        for(iCnt = 1; iCnt < iPos -1; iCnt++)
        {
            temp = temp->next;
        }

        toDel = temp->next;

        temp->next = temp->next->next;
        delete toDel;

        iCount--;
    }
}

template <class T>
void singly_ll<T> :: display()
{
    struct Snode<T> * temp = nullptr;

    temp = first;

    while(temp != nullptr)
    {
        std::cout<<"| "<<temp->data<<" | -> ";
        temp = temp -> next;
    }

    std::cout<<"NULL\n";
}

template <class T>
int singly_ll<T> :: count() const
{
    return iCount;
}

template <class T>
void singly_ll<T> :: reverse_ll()
{
    struct Snode<T> * temp = nullptr;
    struct Snode<T> * prev = nullptr;
    struct Snode<T> * Next = nullptr;

    temp = first;

    while(temp != nullptr)
    {
        Next = temp->next;
        temp->next = prev;
        prev = temp;
        temp = Next;
    }

    first = prev;
}

template <class T>
bool singly_ll<T> :: search(T key)
{
    struct Snode<T> * temp = nullptr;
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
int singly_ll<T> :: count_freq(T key)
{
    struct Snode<T> * temp = nullptr;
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
void singly_ll<T> :: generate_ll(const T Arr[], int iSize)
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

    struct Snode<T> * temp = nullptr;
    struct Snode<T> * newn = nullptr;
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
void singly_ll<T> :: clear()
{
    struct Snode<T> * temp = first;

    while(temp != nullptr)
    {
        first = first->next;

        delete temp;

        temp = first;
    }

    iCount = 0;
}

template <class T>
T* singly_ll<T> :: to_array() const
{
    if(first == nullptr)
    {
        return nullptr;
    }

    T *Arr =nullptr;
    struct Snode<T> * temp = nullptr;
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
