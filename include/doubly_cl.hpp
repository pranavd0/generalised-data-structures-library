#pragma once
#include<iostream>
#include "detail/node.hpp"
#include <stdexcept>

template <class T>
class doubly_cl
{
    struct Dnode<T> *first;
    struct Dnode<T> *last; 
    int iCount;

    public:
        doubly_cl();
        doubly_cl(const doubly_cl &obj);
        doubly_cl& operator=(const doubly_cl &obj);
        ~doubly_cl();
        void insert_first(T iNo);
        void insert_last(T iNo);
        void insert_at_pos(T iNo, int iPos);
        void delete_first();
        void delete_last();
        void delete_at_pos(int iPos);
        void display();
        int count() const;
        int count_freq(T key);
        bool search(T key);
        void generate_ll(const T Arr[], int iSize);
        void clear();
        T* to_array() const;
};

template <class T>
doubly_cl<T> :: doubly_cl()
{
    first = nullptr;
    last = nullptr;
    iCount = 0;
}

template <class T>
doubly_cl<T> :: doubly_cl(const doubly_cl &obj)
{
    first = nullptr;
    last = nullptr;
    iCount = 0;

    T *Arr = nullptr;

    Arr = obj.to_array();

    generate_ll(Arr, obj.iCount);

    delete[] Arr;
}

template <class T>
doubly_cl<T>& doubly_cl<T> :: operator=(const doubly_cl &obj)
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
doubly_cl<T> :: ~doubly_cl()
{
    clear();
}

template <class T>
void doubly_cl<T> :: insert_first(T iNo)
{
    struct Dnode<T> *newn = nullptr;

    newn = new Dnode<T>();

    newn->next = nullptr;
    newn->data = iNo;
    newn->prev = nullptr;

    if(first == nullptr && last == nullptr)
    {
        first = newn;
        last = newn;
    }
    else
    {
        newn->next = first;
        first->prev = newn;
        first=newn;
    }

    last->next = first;
    first->prev = last;
    iCount++;
}

template <class T>
void doubly_cl<T> :: insert_last(T iNo)
{
    struct Dnode<T> *newN = nullptr;

    newN = new Dnode<T>();

    newN->next = nullptr;
    newN->data = iNo;
    newN->prev = nullptr;

    if(first == nullptr && last == nullptr)
    {
        first = newN;
        last = newN;
    }
    else
    {
        last->next = newN;
        newN->prev = last;
        last = newN;
    }

    last->next = first;
    first->prev = last;
    iCount++;
}

template <class T>
void doubly_cl<T> :: insert_at_pos(T iNo, int iPos)
{
    struct Dnode<T> *temp = nullptr;
    struct Dnode<T> *newN = nullptr;
    int iCnt = 0;

    if(iPos<1 || iPos>iCount+1)
    {
        std::cout<<("Invalid Index!\n");
        return;
    }

    if(iPos==1)
    {
        insert_first(iNo);
    }
    else if(iPos == iCount + 1)
    {
        insert_last(iNo);
    }
    else
    {
        newN= new Dnode<T>();

        newN->next = nullptr;
        newN->data = iNo;

        temp = first;

        for(iCnt = 1; iCnt < iPos - 1; iCnt++)
        {
            temp=temp->next;
        }

        newN->next = temp->next;
        temp->next->prev = newN;
        temp->next = newN;
        newN->prev = temp;

        iCount++;
    }
}

template <class T>
void doubly_cl<T> :: delete_first()
{
    if(first == nullptr && last == nullptr)
    {
        return;
    }
    else if(first == last)
    {
        delete first;
        first = nullptr;
        last = nullptr;
    }
    else
    {
        first = first->next;
        delete last->next;

        last->next= first;
        first->prev = last;
    }

    iCount--;
}

template <class T>
void doubly_cl<T> :: delete_last()
{   
    if(first == nullptr && last == nullptr)
    {
        return;
    }
    else if(first == last)
    {
        delete first;
        first = nullptr;
        last = nullptr;
    }
    else
    {
        last = last->prev;
        delete last->next;
        
        last->next = first;
        first->prev = last;
    }

    iCount--;
}

template <class T>
void doubly_cl<T> :: delete_at_pos(int iPos)
{
    struct Dnode<T> *temp = nullptr;
    struct Dnode<T> *toDel = nullptr;
    int iCnt = 0;

    if(iPos<1 || iPos>iCount)
    {
        std::cout<<("Invalid Index!\n");
        return;
    }

    if(iPos==1)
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

        for(iCnt = 1; iCnt < iPos - 1; iCnt++)
        {
            temp=temp->next;
        }

        toDel=temp->next;
        temp->next = temp->next->next;
        temp->next->prev = temp;
        delete toDel;

        iCount--;
    }
}

template <class T>
void doubly_cl<T> :: display()
{
    if(first == nullptr && last == nullptr)
    {
        std::cout<<("NULL\n");
        return;
    }

    struct Dnode<T> *temp = nullptr;

    temp = first;

    do 
    {
        std::cout<<"| "<<temp->data<<" | <=> ";
        temp = temp->next;
    }while(temp!= last->next);

    std::cout<<("head\n");
}

template <class T>
int doubly_cl<T> :: count() const
{
    return iCount;
}

template <class T>
int doubly_cl<T> :: count_freq(T key)
{
    if(first == nullptr && last == nullptr)
    {
        return 0;
    }

    struct Dnode<T> *temp = nullptr;
    int iFreq = 0;

    temp = first;

    do
    {
        if(temp->data == key)
        {
            iFreq++;
        }

        temp = temp->next;
    }while(temp != last->next);

    return iFreq;
}

template <class T>
bool doubly_cl<T> :: search(T key)
{
    if(first == nullptr && last == nullptr)
    {
        return false;
    }

    struct Dnode<T> *temp = nullptr;
    bool bFlag = false; 

    temp = first;

    do
    {
        if(temp->data == key)
        {
            bFlag = true;
            break;
        }

        temp = temp->next;
    }while(temp != last->next);

    return bFlag;
}

template <class T>
void doubly_cl<T> :: generate_ll(const T Arr[], int iSize)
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

    last = newn;
    last->next = first;
    first->prev = last;
}

template <class T>
void doubly_cl<T> :: clear()
{
    if(first == nullptr && last == nullptr)
        return;

    last->next = nullptr;  

    struct Dnode<T> *temp = first;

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
T* doubly_cl<T> :: to_array() const
{
    if(first == nullptr && last == nullptr)
    {
        return nullptr;
    }

    T *Arr =nullptr;
    struct Dnode<T> *temp = nullptr;
    int iCnt = 0;

    Arr = new T[iCount];
    temp = first;

    do
    {
        Arr[iCnt] = temp->data;
        temp = temp->next;

        iCnt++;
    }while(temp != last->next);

    return Arr;
}
