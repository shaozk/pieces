
class Base {
  
};

class PrivateChild : private Base {
  
};

int main() {
  Base* base2 = new PrivateChild();  // cannot cast to its private base class
  return 0;
}
