#include <memory>
#include <iostream>

template<typename T>
class TinySharedFromThis {
public:
  std::shared_ptr<T> shared_from_this() {
    std::shared_ptr<T> shared = weak_.lock();
    if (!shared) throw std::bad_weak_ptr();
    return shared;
  }

  void accept_owner(const std::shared_ptr<T>& owner) {
    if (weak_.expired()) weak_ = owner;
  }
private:
  std::weak_ptr<T> weak_;
};

class Foo : public TinySharedFromThis<Foo> {
};

int main() {
  auto foo = std::make_shared<Foo>();
  foo->accept_owner(foo);
  auto tmp = foo->shared_from_this();
  std::cout << foo.use_count() << " " << tmp.use_count() << std::endl;
  return 0;
}
