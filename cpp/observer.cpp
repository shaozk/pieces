#include <iostream>
#include <string>
#include <vector>

class Observer {
public:
  virtual ~Observer() {}
  virtual void update(const std::string& msg) = 0;
};

class AObserver : public Observer {
public:
  explicit AObserver(const std::string name) : name_(name) {}
  void update(const std::string& msg) override {
    std::cout << "AObserver::" << name_ << "::" << msg << std::endl;
  }
private:
  std::string name_;
};


class BObserver : public Observer {
public:
  explicit BObserver(const std::string name) : name_(name) {}
  void update(const std::string& msg) override {
    std::cout << "BObserver::" << name_ << "::" << msg << std::endl;
  }
private:
  std::string name_;
};

class Observable {
public:
  void register_(Observer* x) {
    observers_.push_back(x);
  }

  void notifyObserver() {
    for (Observer* x : observers_) {
      x->update("msg");
    }
  }
private:
  std::vector<Observer*> observers_;
};

int main() {
  Observable observable;
  Observer* o1 = new AObserver("A");
  Observer* o2 = new BObserver("B");
  observable.register_(o1);
  observable.register_(o2);
  observable.notifyObserver();
  return 0;
}
