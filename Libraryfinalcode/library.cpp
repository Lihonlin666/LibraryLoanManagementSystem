#include "Library.h"
#include "NormalBook.h"
#include "Magazine.h"
#include "EBook.h"
#include "Student.h"
#include "Teacher.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include "DateUtil.h"

namespace
{
    const char* BOOK_FILE = "books.dat";
    const char* USER_FILE = "users.dat";
    const char* RECORD_FILE = "records.dat";

    // 把一行按 '|' 切开
    vector<string> splitLine(const string& line)
    {
        vector<string> out;
        string cur;
        for (char c : line)
        {
            if (c == '|')
            {
                out.push_back(cur);
                cur.clear();
            }
            else
            {
                cur += c;
            }
        }
        out.push_back(cur);
        if (!out.back().empty() && out.back().back() == '\r')
            out.back().pop_back();
        return out;
    }
}

Library::Library() {}

Library::~Library()
{
    clearAll();
}

void Library::clearAll()
{
    for (auto p : bookList) delete p;
    for (auto p : userList) delete p;
    bookList.clear();
    userList.clear();
}

void Library::addNewBook(Book* b)
{
    bookList.push_back(b);
}

bool Library::deleteBook(string barcode)
{
    for (auto it = bookList.begin(); it != bookList.end(); ++it)
    {
        if ((*it)->getBarcode() == barcode)
        {
            if (!(*it)->getIsAvailable())
            {
                cout << "[删除失败]该图书已经被借出，不能删除！" << endl;
                return false;
            }
            Book* dead = *it;
            bookList.erase(it);
            // 历史记录里指向这本书的指针也要一起清掉，否则会变成野指针
            for (auto u : userList)
                u->removeRecordsOf(dead);
            delete dead;
            cout << "[删除成功]图书条码：" << barcode << endl;
            return true;
        }
    }
    cout << "[删除失败]找不到该条码的图书！" << endl;
    return false;
}

void Library::addUser(User* u)
{
    userList.push_back(u);
}

bool Library::deleteUser(string uid)
{
    for (auto it = userList.begin(); it != userList.end(); ++it)
    {
        if ((*it)->getUserId() == uid)
        {
            if ((*it)->getBorrowCount() > 0)
            {
                cout << "[删除失败]该用户还有 " << (*it)->getBorrowCount()
                    << " 本书未归还，不能删除！" << endl;
                return false;
            }
            User* dead = *it;
            userList.erase(it);
            delete dead;
            cout << "[删除成功]用户ID：" << uid << endl;
            return true;
        }
    }
    cout << "[删除失败]找不到该ID的用户！" << endl;
    return false;
}

Book* Library::findBookByBarcode(string bar)
{
    for (auto b : bookList)
    {
        if (b->getBarcode() == bar)
            return b;
    }
    return nullptr;
}

User* Library::findUserById(string uid)
{
    for (auto u : userList)
    {
        if (u->getUserId() == uid)
            return u;
    }
    return nullptr;
}

void Library::showAllBooks() const
{
    cout << "\n=========馆藏全部图书=========\n";
    for (auto b : bookList)
    {
        b->showInfo();
    }
}

void Library::showAllUsers() const
{
    cout << "\n=========注册用户列表（学生+教师）=========\n";
    for (auto u : userList)
    {
        cout << "ID:" << u->getUserId()
            << " 姓名:" << u->getUserName()
            << " 院系:" << (u->getDept().empty() ? "未填写" : u->getDept())
            << " 当前已借:" << u->getBorrowCount()
            << "/" << u->getMaxBorrow() << endl;
    }
}

// ======================= 存 档 =======================
// books.dat   类型|条码|书名|ISBN|作者|出版社|是否可借(1/0)|附加信息(期号或链接)
// users.dat   类型|ID|姓名|院系
// records.dat 用户ID|图书条码|借书日期|应还日期|还书日期|罚金
void Library::saveAll() const
{
    ofstream fb(BOOK_FILE);
    for (const Book* b : bookList)
    {
        fb << b->getType() << '|' << b->getBarcode() << '|' << b->getBookName() << '|'
            << b->getISBN() << '|' << b->getAuthor() << '|' << b->getPublisher() << '|'
            << (b->getIsAvailable() ? 1 : 0) << '|' << b->getExtra() << '\n';
    }
    fb.close();

    ofstream fu(USER_FILE);
    for (const User* u : userList)
    {
        fu << u->getUserType() << '|' << u->getUserId() << '|' << u->getUserName()
            << '|' << u->getDept() << '\n';
    }
    fu.close();

    ofstream fr(RECORD_FILE);
    for (const User* u : userList)
    {
        for (const auto& r : u->getRecords())
        {
            fr << u->getUserId() << '|' << r.getBook()->getBarcode() << '|'
                << r.getBorrowDate() << '|' << r.getDueDate() << '|'
                << r.getReturnDate() << '|' << r.getFine() << '\n';
        }
    }
    fr.close();
}

// ======================= 读 档 =======================
bool Library::loadAll()
{
    clearAll();
    bool gotData = false;

    ifstream fb(BOOK_FILE);
    if (fb)
    {
        gotData = true;
        string line;
        while (getline(fb, line))
        {
            if (line.empty()) continue;
            vector<string> f = splitLine(line);
            if (f.size() < 7) continue;
            string extra = (f.size() >= 8) ? f[7] : "";
            Book* b = nullptr;
            if (f[0] == "MAGAZINE")
                b = new Magazine(f[2], f[1], f[3], f[4], f[5], extra);
            else if (f[0] == "EBOOK")
                b = new EBook(f[2], f[1], f[3], f[4], f[5], extra);
            else
                b = new NormalBook(f[2], f[1], f[3], f[4], f[5]);
            b->setIsAvailable(f[6] != "0");
            bookList.push_back(b);
        }
    }

    ifstream fu(USER_FILE);
    if (fu)
    {
        gotData = true;
        string line;
        while (getline(fu, line))
        {
            if (line.empty()) continue;
            vector<string> f = splitLine(line);
            if (f.size() < 3) continue;
            string dept = (f.size() >= 4) ? f[3] : "未填写";   // 兼容旧的 3 列数据
            if (f[0] == "S")
                userList.push_back(new Student(f[1], f[2], dept));
            else if (f[0] == "T")
                userList.push_back(new Teacher(f[1], f[2], dept));
        }
    }

    ifstream fr(RECORD_FILE);
    if (fr)
    {
        gotData = true;
        string line;
        while (getline(fr, line))
        {
            if (line.empty()) continue;
            vector<string> f = splitLine(line);
            if (f.size() >= 6)                 // 新格式：借书|应还|实还|罚金
            {
                User* u = findUserById(f[0]);
                Book* b = findBookByBarcode(f[1]);
                if (!u || !b) continue;
                BorrowRecord rec(b, f[2], f[3]);
                if (!f[4].empty())
                    rec.setReturnInfo(f[4], atof(f[5].c_str()));
                u->addRecord(rec);
                if (f[4].empty())
                    u->addBorrowedBook(b);   // 没还的书，恢复成“当前借阅”
            }
            else if (f.size() == 5)            // 旧格式：没有应还日期，按期限补出来
            {
                User* u = findUserById(f[0]);
                Book* b = findBookByBarcode(f[1]);
                if (!u || !b) continue;
                string borrow = normalizeDate(f[2]);
                BorrowRecord rec(b, borrow, addDays(borrow, BorrowRecord::LOAN_DAYS));
                if (!f[3].empty())
                    rec.setReturnInfo(f[3], atof(f[4].c_str()));
                u->addRecord(rec);
                if (f[3].empty())
                    u->addBorrowedBook(b);
            }
        }
    }

    return gotData;
}

void Library::initDefaultData()
{
    addNewBook(new NormalBook("C++ Primer", "B001", "978xxxx", "Lippman", "人民邮电出版社"));
    addNewBook(new Magazine("计算机学报", "M001", "978m1", "编辑部", "科学出版社", "2026-05"));
    addNewBook(new EBook("C++在线文档", "E001", "978e1", "C++标准委员会", "开放出版社", "https://cppreference.com"));

    addUser(new Student("2026001", "张三", "计算机学院"));
    addUser(new Student("2026002", "李四", "软件学院"));
    addUser(new Teacher("T001", "王教授", "计算机学院"));
}
