#ifndef __PRINTJOB_H
#define __PRINTJOB_H

using namespace std;

class PrintJob {
private:
  int priority;
  int jobNumber;
  int numPages;

public:
  PrintJob (int priority, int jobNumber, int numPages);
  int getPriority() const;
  int getJobNumber() const;
  int getPages() const;
  //You can add additional functions here
};
#endif