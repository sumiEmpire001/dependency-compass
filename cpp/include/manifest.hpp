#pragma once
#include <cctype>
#include <set>
#include <string>
#include <vector>
namespace compass {
struct Package { std::string name,version; };
inline std::vector<std::string> inspect(const std::vector<Package>& packages) {
 std::vector<std::string> issues;std::set<std::string> names;
 if(packages.size()>10000){issues.push_back("package_limit");return issues;}
 for(std::size_t i=0;i<packages.size();++i){
  const auto& p=packages[i];bool valid=!p.name.empty();
  for(unsigned char c:p.name) if(!(std::isalnum(c)||c=='-'||c=='_'||c=='.')) valid=false;
  if(!valid) issues.push_back("invalid_name:"+std::to_string(i));
  if(!names.insert(p.name).second) issues.push_back("duplicate:"+p.name);
  if(p.version.empty()) {issues.push_back("missing_version:"+p.name);continue;}
  bool exact=true;for(unsigned char c:p.version) if(!(std::isdigit(c)||c=='.')) exact=false;
  if(!exact||p.version.find_first_of("0123456789")==std::string::npos||p.version.front()=='.'||p.version.back()=='.'||p.version.find("..")!=std::string::npos) issues.push_back("not_exact_pin:"+p.name);
 }
 return issues;
}
}