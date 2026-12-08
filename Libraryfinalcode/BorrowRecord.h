#pragma once
#include <string>
#include "Book.h"
using namespace std;

class BorrowRecord
{
public:
    static constexpr int    LOAN_DAYS    = 14;   // 借阅期限：两周
    static constexpr double FINE_PER_DAY = 0.5;  // 逾期罚金：元/天

private:
    Book* book;
    string borrowDate;      // 借出日期
    string dueDate;         // 应还日期 = 借出日期 + LOAN_DAYS
    string returnDate;      // 实际归还日期，空串表示未还
    double fine;            // 罚金
public:
    BorrowRecord(Book* b, string bDate, string dDate);

    Book*  getBook() const;
    string getBorrowDate() const;
    string getDueDate() const;
    string getReturnDate() const;
    double getFine() const;
    bool   isReturned() const;                      // 还书日期非空

    int    overdueDays(const string& checkDate) const;    // 相对 checkDate 的逾期天数，未逾期为 0
    double calculateFine(const string& checkDate) const;  // 逾期天数 × FINE_PER_DAY

    void setReturnInfo(string rDate, double f);
};
