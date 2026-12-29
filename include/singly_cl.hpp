#pragma once
#include<iostream>
#include "detail/node.hpp"
#include <stdexcept>

template <class T>
class singly_cl
{
    struct Snode<T> *first;
    struct Snode<T> *last;
    int iCount;

    public:
        singly_cl();
        singly_cl(const singly_cl &obj);
        singly_cl& operator=(const singly_cl &obj);
        ~singly_cl();
        void insert_first(T iNo);
        void insert_last(T iNo);
        void insert_at_pos(T iNo, int iPos);
        void delete_first();
        void delete_last();
        void delete_at_pos(int iPos);
        void display();
        int count() const;
        bool search(T key);
        int count_freq(T key);
        void generate_ll(const T Arr[], int iSize);
        void clear();
        T* to_array() const;
};

template <class T>
singly_cl<T> :: singly_cl()
{
    first = nullptr;
    last = nullptr;
    iCount = 0;
}

template <class T>
singly_cl<T> :: singly_cl(const singly_cl &obj)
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
singly_cl<T>& singly_cl<T> :: operator=(const singly_cl &obj)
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
singly_cl<T> :: ~singly_cl()
{
    clear();
}

template <class T>
void singly_cl<T> :: insert_first(T iNo)
{
    struct Snode<T> *newN = nullptr;

    newN = new Snode<T>();

    newN->next = nullptr;
    newN->data = iNo;

    if(first == nullptr && last == nullptr)
    {
        first = newN;
        last = newN;
    }
    else
    {
        newN->next = first;
        first=newN;
    }

    last->next = first;
    iCount++;
}

template <class T>
void singly_cl<T> :: insert_last(T iNo)
{
    struct Snode<T> *newN = nullptr;

    newN = new Snode<T>();

    newN->next = nullptr;
    newN->data = iNo;

    if(first == nullptr && last == nullptr)
    {
        first = newN;
        last = newN;
    }
    else
    {
        last->next = newN;
        last = newN;
    }

    last->next = first;
    iCount++;
}

template <class T>
void singly_cl<T> :: insert_at_pos(T iNo, int iPos)
{
    struct Snode<T> *temp = nullptr;
    struct Snode<T> *newN = nullptr;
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
        newN= new Snode<T>();

        newN->next = nullptr;
        newN->data = iNo;

        temp = first;

        for(iCnt = 1; iCnt < iPos - 1; iCnt++)
        {
            temp=temp->next;
        }

        newN->next=temp->next;
        temp->next = newN;

        iCount++;
    }
}

template <class T>
void singly_cl<T> :: delete_first()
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
    }

    iCount--;
}

template <class T>
void singly_cl<T> :: delete_last()
{
    struct Snode<T> *temp = nullptr;
    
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
        temp = first;

        while(temp->next != last)
        {
            temp = temp->next;
        }

        temp->next = nullptr;
        delete last;
        last = temp;

        last->next = first;
    }

    iCount--;
}

template <class T>
void singly_cl<T> :: delete_at_pos(int iPos)
{
    struct Snode<T> *temp = nullptr;
    struct Snode<T> *toDel = nullptr;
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
        delete toDel;

        iCount--;
    }
}

template <class T>
void singly_cl<T> :: display()
{
    if(first == nullptr && last == nullptr)
    {
        std::cout<<("NULL\n");
        return;
    }

    struct Snode<T> *temp = nullptr;

    temp = first;

    do 
    {
        std::cout<<"| "<<temp->data<<" | -> ";
        temp = temp->next;
    }while(temp!= last->next);

    std::cout<<("head\n");
}

template <class T>
int singly_cl<T> :: count() const
{
    return iCount;
}

template <class T>
bool singly_cl<T> :: search(T key)
{
    if(first == nullptr && last == nullptr)
    {
        return false;
    }

    struct Snode<T> *temp = nullptr;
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
int singly_cl<T> :: count_freq(T key)
{
    if(first == nullptr && last == nullptr)
    {
        return 0;
    }

    struct Snode<T> *temp = nullptr;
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
void singly_cl<T> :: generate_ll(const T Arr[], int iSize)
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
    last->next = first;
}

template <class T>
void singly_cl<T> :: clear()
{
    if(first == nullptr && last == nullptr)
        return;

    last->next = nullptr;  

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
T* singly_cl<T> :: to_array() const
{
    if(first == nullptr && last == nullptr)
    {
        return nullptr;
    }

    T *Arr =nullptr;
    struct Snode<T> *temp = nullptr;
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
