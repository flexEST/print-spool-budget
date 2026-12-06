#include <charconv>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
using N=std::uint64_t;
N num(const std::string& s){
 N n=0; auto p=std::from_chars(s.data(),s.data()+s.size(),n);
 if(p.ec!=std::errc{}||p.ptr!=s.data()+s.size()||!n||n>1000000) throw std::runtime_error("expected integer from 1 to 1000000: "+s);
 return n;
}
struct Job{std::string name,mode;N pages,copies;};
int main(int argc,char** argv){
 try{
 if(argc!=3) throw std::runtime_error("usage: print-spool-budget TRAY_SIZE JOBS_TSV");
 const N cap=num(argv[1]); std::ifstream in(argv[2]); if(!in)throw std::runtime_error("cannot open job manifest");
 std::vector<Job> jobs;std::string line;N row=0;
 if(!std::getline(in,line))throw std::runtime_error("missing header");
 if(!line.empty()&&line.back()=='\r')line.pop_back();
 if(line!="job\tpages\tcopies\tmode") throw std::runtime_error("wrong header");
 ++row;
 while(std::getline(in,line)){
  ++row; if(!line.empty()&&line.back()=='\r')line.pop_back();
  std::vector<std::string> v;std::stringstream ss(line);std::string col;
  while(std::getline(ss,col,'\t'))v.push_back(col);
  if(v.size()!=4||v[0].empty()||line.back()=='\t')throw std::runtime_error("malformed row "+std::to_string(row));
  if(v[3]!="simplex"&&v[3]!="duplex"&&v[3]!="booklet")throw std::runtime_error("unknown print mode at row "+std::to_string(row));
  if(jobs.size()==100000)throw std::runtime_error("job limit exceeded");
  jobs.push_back({v[0],v[3],num(v[1]),num(v[2])});
 }
 if(in.bad())throw std::runtime_error("error reading job manifest");
 if(jobs.empty())throw std::runtime_error("no jobs");
 std::cout<<"job\tsheets_per_copy\tsheets\tblanks\treloads\ttray_left\n";
 N used=0,left=cap,reloads=0,pad=0;
 for(const auto& j:jobs){
  const N slots=j.mode=="simplex"?1:j.mode=="duplex"?2:4;
  const N copy=(j.pages+slots-1)/slots,sheets=copy*j.copies,blanks=(copy*slots-j.pages)*j.copies;
  N refills=0;
  if(sheets>left){
    const N over=sheets-left;refills=(over+cap-1)/cap;left=refills*cap-over;
  }else left-=sheets;
  used+=sheets;pad+=blanks;reloads+=refills;
  std::cout<<j.name<<'\t'<<copy<<'\t'<<sheets<<'\t'<<blanks<<'\t'<<refills<<'\t'<<left<<'\n';
 }
 std::cout<<"TOTAL\t-\t"<<used<<'\t'<<pad<<'\t'<<reloads<<'\t'<<left<<'\n';
 }catch(const std::exception& e){std::cerr<<"print-spool-budget: "<<e.what()<<'\n';return 2;}
}
