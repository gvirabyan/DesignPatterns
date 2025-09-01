#include <iostream>
#include <vector>

class Dog;
class Cat;
class IVisitor {
public:
	virtual void Visit(Dog* dog) = 0;
	virtual void Visit(Cat* cat) = 0;
};

class Animal {
private:
	std::string m_name;
public:
	Animal(std::string name) : m_name(name){}

	std::string GetName() {
    	return m_name;
	}
	virtual void Accept(IVisitor* visitor) = 0;
	virtual void MakeNoise() = 0;
	virtual ~Animal(){}
};

class Dog : public Animal {
public:
	Dog(std::string name) : Animal(name){}

	void Accept(IVisitor* visitor) override {
		visitor->Visit(this);    	
	}
	void MakeNoise() override{
    	std::cout<<" Haf\n";
	}
};

class Cat : public Animal {
public:
	Cat(std::string name) : Animal(name) {}

	void Accept(IVisitor* visitor) override {
    	visitor->Visit(this);	
	}
	void MakeNoise() override {
    	std::cout<<" Meow\n";
	}
};


class YellowVisit : public IVisitor {
public:
	void Visit(Dog* dog) override {
    
	std::cout<<"\033[33m"<<dog->GetName();
	dog->MakeNoise();
	std::cout<<"\033[0m";
	}

	void Visit(Cat* cat) override {
		std::cout<<"\033[33m"<<cat->GetName();
		cat->MakeNoise();
		std::cout<<"\033[0m";
	}
};

class GreenVisit : public IVisitor {
public:
	void Visit(Dog* dog) override {
    
			std::cout<<"\033[32m"<<dog->GetName();
			dog->MakeNoise();
	std::cout<<"\033[0m";
	}

	void Visit(Cat* cat) override {
		std::cout<<"\033[32m"<<cat->GetName();
		cat->MakeNoise();
		std::cout<<"\033[0m";
	}
};
int main() {

	std::vector<Animal*> animals;
	animals.push_back(new Dog("Arjuk"));
	animals.push_back(new Cat("Murka"));
	YellowVisit yellowVisit;
	GreenVisit greenVisit;
	for(Animal* animal:animals) {
    	animal->Accept(&yellowVisit);
	}
	for(Animal* animal:animals) {
    	animal->Accept(&greenVisit);
	}
	for (auto a : animals) delete a;
	return 0;
}

