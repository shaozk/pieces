#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <memory>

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
  void register_(std::weak_ptr<Observer> x) {
    std::lock_guard<std::mutex> lock(mutex_);
    observers_.push_back(x);
  }

  void notifyObserver() {
    std::lock_guard<std::mutex> lock(mutex_);
    Iterator it = observers_.begin();
    while (it != observers_.end()) {
      std::shared_ptr<Observer> obj(it->lock());
      if (obj) {
        obj->update("msg");
        ++it;
      } else {
        it = observers_.erase(it);
      }
    }
  }
private:
  std::mutex mutex_;
  std::vector<std::weak_ptr<Observer>> observers_;
  typedef std::vector<std::weak_ptr<Observer>>::iterator Iterator;
};

void race_sample1() {
  Observable observable;
  const int kNum = 10;
  std::thread t1([&]{
                 for (int i = 0; i < kNum; ++i) {
                   Observer* o1 = new AObserver("A");
                   std::shared_ptr<Observer> obj(o1);
                   observable.register_(obj);
                 }});
  std::thread t2([&]{
                for (int i = 0; i < kNum; ++i) {
                  Observer* o2 = new BObserver("B");
                  std::shared_ptr<Observer> obj(o2);
                  observable.register_(obj);
                }});
  t1.join();
  t2.join();
  observable.notifyObserver();
}

void race_sample2() {
  Observable observable;
  std::thread t1([&]{
                   while (true) {
                     Observer* o1 = new AObserver("A");
                     std::shared_ptr<Observer> obj(o1);
                     observable.register_(obj);
                   }
                 });
  std::thread t2([&]{
                   while (true) {
                     observable.notifyObserver();
                   }
                 });
  t1.join();
  t2.join();
}


int main() {
  // race_sample1();
  race_sample2();
  return 0;
}
