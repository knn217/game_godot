#pragma once
// C++ standard
#include <cassert>

#define SNGLTON(class)          class::_get_singleton()
#define SNGLTON_PTR(class)      class::_get_singleton_ptr()

template<typename T>
class Singleton {
public:
    Singleton(){ mSingleton = static_cast<T*>(this); };
    ~Singleton(){ assert(mSingleton); mSingleton = nullptr; };
    static T &_get_singleton() { assert( mSingleton ); return ( *mSingleton ); }
    static T *_get_singleton_ptr() { return mSingleton; }
protected:
    static inline T *mSingleton;
    Singleton( const Singleton<T> & );
    Singleton &operator=( const Singleton<T> & );
};
