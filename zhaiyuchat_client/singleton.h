#ifndef SINGLETON_H
#define SINGLETON_H

#include "global.h"

template <typename T>
class Singleton{
protected:
    Singleton() = default;                                          //默认构造函数
    Singleton(const Singleton<T>&) = delete;                        //删除拷贝构造
    Singleton<T>& operator = (const Singleton<T>& st) = delete;     //删除赋值运算符

    static std::shared_ptr<T> _instance;

public:
    static std::shared_ptr<T> GetInstance(){
        static std::once_flag s_flag;
        std::call_once(s_flag,[&](){
            _instance = std::shared_ptr<T>(new T);
        });

        return _instance;
    }
    // C++11后保证静态局部变量初始化是线程安全的，编译器会自动加锁
    //以下写法同样正确
    // static T& GetInstance() {
    //     static T _instance;
    //     return _instance;
    // }

    void PrintAddress(){
        std::cout << _instance.get() << std::endl;
    }

    ~Singleton(){
        std::cout << "this is singleton destruct" << std::endl;
    }
};

template <typename T>
std::shared_ptr<T> Singleton<T>::_instance = nullptr;

#endif // SINGLETON_H






























