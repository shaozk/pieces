#include <iostream>
#include <memory>

class DoubleFree {
public:
  ~DoubleFree() { std::cout << "double free" << std::endl; }
  std::shared_ptr<DoubleFree> getPtr() {
    return std::shared_ptr<DoubleFree>(this);
  }
};

int main() {
  auto s = std::make_shared<DoubleFree>();
  auto c = s->getPtr();
  std::cout << "s.use_count() = " << s.use_count() << std::endl;
  std::cout << "c.use_count() = " << c.use_count() << std::endl;
  return 0;
}
