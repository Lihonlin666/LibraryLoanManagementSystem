#include "User.h"
#include "DateUtil.h"
#include <iostream>

using namespace std;

User::User(const string& id, const string& name, const string& department, int maxNum)
{
    this->userId = id;
    this->userName = name;
    this->dept = department;
    this->maxBorrow = maxNum;
}

bool User::borrowBook(Book* pBook, const string& borrowDate)
{
    if (pBook == nullptr) return false;
    if (!isValidDate(borrowDate))
    {
        cout << "[借阅失败]借书日期无效，应为 YYYY-MM-DD：" << borrowDate << endl;
        return false;
    }
    if (!pBook->getIsAvailable())
    {
        cout << "[借阅失败]《" << pBook->getBookName() << "》已被借出" << endl;
        return false;
    }
    if ((int)borrowedBooks.size() >= maxBorrow)
    {
        cout << "[借阅失败]" << userName << " 已达最大借阅数 " << maxBorrow << " 本" << endl;
        return false;
    }

    // 借出日期由用户输入（允许 2026-12-4 这种写法，统一补零），应还日期 = 借出日期 + 借阅期限
    string borrow = normalizeDate(borrowDate);
    string due    = addDays(borrow, BorrowRecord::LOAN_DAYS);

    pBook->setIsAvailable(false);
    borrowedBooks.push_back(pBook);
    BorrowRecord rec(pBook, borrow, due);
    recordList.push_back(rec);

    cout << "[借阅成功]" << userName << " 借出《" << pBook->getBookName()
        << "》 借出日期:" << borrow << " 应还日期:" << due
        << "（借阅期限 " << BorrowRecord::LOAN_DAYS << " 天）" << endl;
    return true;
}

bool User::returnBook(Book* pBook, const string& retDate)
{
    if (pBook == nullptr) return false;
    if (!isValidDate(retDate))
    {
        cout << "[归还失败]还书日期无效，应为 YYYY-MM-DD：" << retDate << endl;
        return false;
    }

    bool found = false;
    for (auto it = borrowedBooks.begin(); it != borrowedBooks.end(); ++it)
    {
        if (*it == pBook)
        {
            borrowedBooks.erase(it);
            found = true;
            break;
        }
    }
    if (!found)
    {
        cout << "[归还失败]该用户没有借阅《" << pBook->getBookName() << "》" << endl;
        return false;
    }

    string ret = normalizeDate(retDate);
    pBook->setIsAvailable(true);

    for (auto& rec : recordList)
    {
        if (rec.getBook() == pBook && !rec.isReturned())
        {
            int    od   = rec.overdueDays(ret);
            double fine = rec.calculateFine(ret);
            rec.setReturnInfo(ret, fine);

            cout << "[归还成功]" << userName << " 归还《" << pBook->getBookName()
                 << "》 应还日期:" << rec.getDueDate() << " 归还日期:" << ret;
            if (od > 0)
                cout << " 逾期 " << od << " 天，罚金 " << fine << " 元" << endl;
            else
                cout << " 未逾期，罚金 0 元" << endl;
            break;
        }
    }
    return true;
}

void User::showBorrowed() const
{
    cout << "\n====== " << userName << " (" << userId << ") 当前借阅 ("
         << borrowedBooks.size() << ") ======" << endl;
    if (borrowedBooks.empty())
    {
        cout << "无" << endl;
        return;
    }
    for (const auto pb : borrowedBooks)
    {
        if (!pb) continue;
        string due;
        for (const auto& r : recordList)
        {
            if (r.getBook() == pb && !r.isReturned())
            {
                due = r.getDueDate();
                break;
            }
        }
        cout << "- 《" << pb->getBookName() << "》 作者:" << pb->getAuthor()
             << " 应还日期:" << due << endl;
    }
}

void User::showAllRecord() const
{
    cout << "\n====== " << userName << " (" << userId << ") 全部借阅记录 ("
         << recordList.size() << ") ======" << endl;
    if (recordList.empty())
    {
        cout << "无" << endl;
        return;
    }
    for (const auto& r : recordList)
    {
        cout << "《" << r.getBook()->getBookName() << "》"
            << " 借书:" << r.getBorrowDate()
            << " 应还:" << r.getDueDate();
        if (r.isReturned())
        {
            cout << " 实还:" << r.getReturnDate()
                << " 逾期:" << r.overdueDays(r.getReturnDate()) << "天"
                << " 罚金:" << r.getFine() << "元" << endl;
        }
        else
        {
            cout << " 实还:未还 罚金:待还书时按还书日期计算" << endl;
        }
    }
}

string User::getUserId() const
{
    return userId;
}
string User::getUserName() const
{
    return userName;
}

string User::getDept() const
{
    return dept;
}

void User::setDept(const string& d)
{
    dept = d;
}
int User::getBorrowCount() const
{
    return (int)borrowedBooks.size();
}
int User::getMaxBorrow() const
{
    return maxBorrow;
}

string User::getUserType() const
{
    return "U";
}

const vector<BorrowRecord>& User::getRecords() const
{
    return recordList;
}

void User::addBorrowedBook(Book* b)
{
    borrowedBooks.push_back(b);
}

void User::addRecord(const BorrowRecord& rec)
{
    recordList.push_back(rec);
}

void User::removeRecordsOf(Book* b)
{
    for (auto it = recordList.begin(); it != recordList.end(); )
    {
        if (it->getBook() == b)
            it = recordList.erase(it);
        else
            ++it;
    }
}