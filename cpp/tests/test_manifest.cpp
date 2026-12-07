#include "manifest.hpp"
#include <cassert>
int main(){using namespace compass;
 auto issues=inspect({{"requests","2.32.0"},{"numpy","1.26.4"}});
 assert(issues.empty());
 issues=inspect({{"requests",""},{"requests",">=2.0"},{"bad name","1.0"}});
 assert(issues.size()>=4);
 issues=inspect({{"lib","1..2"}});assert(!issues.empty());
 return 0;
}