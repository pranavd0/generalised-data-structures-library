#pragma once

template <class T>
struct Snode
{
    T data;
    Snode<T> *next;
};

template <class T>
struct Dnode
{
    T data;
    Dnode<T> *next;
    Dnode<T> *prev;
};