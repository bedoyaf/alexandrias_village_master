#include <iostream>



class Observable {
public:
    std::string data_;
public:
    Observable(const std::string& data) :data_(data) { std::cout << "ctor" << std::endl; };
    Observable(const Observable& other) :data_(other.data_) { std::cout << "ctor copy" << std::endl; };
    Observable(Observable&& other) noexcept: data_(std::move(other.data_)) { std::cout << "ctor move" << std::endl; };

    void print()
    {
        std::cout << "default " << std::endl;
    }
    ~Observable() { std::cout << "destruktandos" << std::endl; }
};

class IntegerObserver :public Observable
{
    IntegerObserver(const std::string& data) : Observable(data)
    {
        std::cout << "IntigerObserver:ctor" << std::endl;
    }
    ~IntegerObserver() { std::cout << "destruktandos" << std::endl; }
    void print()
    {
        std::cout << "intiger " << std::endl;
    }
};

std::shared_ptr<Observable> creatFirst()
{
    return std::make_shared<Observable>(Observable("first"));
}

void print(std::shared_ptr<Observable>& value)
{
    std::cout << "print " << value->data_ << std::endl;
}

int main()
{
    std::shared_ptr<Observable> first = creatFirst();
    print(first);
    //.use_cout() printne reference
}

/*
unique pointer oznaèí a jen sám ukayuje
shared pointer pohoda

v úkolu classy node a od ní dedi operace a cislo 

na kopírování to chce virtual metodu copy
*/