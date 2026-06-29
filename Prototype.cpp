#include <iostream>
#include <memory>
#include <unordered_map>
#include <string>

using std::string;

enum class Type {
    PROTOTYPE_1 = 0,
    PROTOTYPE_2
};

class Prototype {
protected:
    string name_;
    float field_ = 0.f;

public:
    explicit Prototype(string name) : name_(std::move(name)) {}
    virtual ~Prototype() = default;

    virtual std::unique_ptr<Prototype> Clone() const = 0;

    virtual void Method(float field) {
        field_ = field;
        std::cout << "Call Method from " << name_ << " with field: " << field_ << std::endl;
    }
};

class ConcretePrototype1 : public Prototype {
private:
    float extra_field1_;

public:
    ConcretePrototype1(string name, float extra_field1)
        : Prototype(std::move(name)), extra_field1_(extra_field1) {
    }

    std::unique_ptr<Prototype> Clone() const override {
        return std::make_unique<ConcretePrototype1>(*this);
    }
};

class ConcretePrototype2 : public Prototype {
private:
    float extra_field2_;

public:
    ConcretePrototype2(string name, float extra_field2)
        : Prototype(std::move(name)), extra_field2_(extra_field2) {
    }

    std::unique_ptr<Prototype> Clone() const override {
        return std::make_unique<ConcretePrototype2>(*this);
    }
};

class PrototypeFactory {
private:
    std::unordered_map<Type, std::unique_ptr<Prototype>> prototypes_;

public:
    PrototypeFactory() {
        prototypes_[Type::PROTOTYPE_1] = std::make_unique<ConcretePrototype1>("PROTOTYPE_1", 50.f);
        prototypes_[Type::PROTOTYPE_2] = std::make_unique<ConcretePrototype2>("PROTOTYPE_2", 60.f);
    }

    std::unique_ptr<Prototype> CreatePrototype(Type type) {
        return prototypes_.at(type)->Clone();
    }
};

void Client(PrototypeFactory& factory) {
    auto p1 = factory.CreatePrototype(Type::PROTOTYPE_1);
    p1->Method(90);

    auto p2 = factory.CreatePrototype(Type::PROTOTYPE_2);
    p2->Method(10);
}

int main() {
    PrototypeFactory factory;
    Client(factory);
    return 0;
}