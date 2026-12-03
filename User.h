#pragma once
#include <string>
#include <vector>
#include "Book.h"
#include "BorrowRecord.h"
using namespace std;

class User
{
protected:
    string userId;
    string userName;
    int maxBorrow;
    vector<Book*> borrowedBooks;
    vector<BorrowRecord> recordList;
public:
    User(const std::string& id, const std::string& name, int maxNum);
    virtual ~User() {}

    virtual bool borrowBook(Book* pBook, const std::string& borrowDate, const std::string& recId);
    virtual bool returnBook(Book* pBook, const std::string& retDate, double fineVal);

    void showBorrowed() const;
    void showAllRecord() const;

    string getUserId() const;
    string getUserName() const;
    int getBorrowCount() const;
    int getMaxBorrow() const;

    // 以下用于存档/读档
    virtual string getUserType() const;              // S=学生 T=教师
    const vector<BorrowRecord>& getRecords() const;  // 全部借阅记录
    void addBorrowedBook(Book* b);                   // 读档时恢复“当前借阅”
    void addRecord(const BorrowRecord& rec);         // 读档时恢复“历史记录”
    void removeRecordsOf(Book* b);                   // 删除图书时清掉指向它的记录
};
