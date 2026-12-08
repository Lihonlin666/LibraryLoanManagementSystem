#pragma once
#include <vector>
#include "Book.h"
#include "User.h"
using namespace std;

class Library
{
private:
    vector<Book*> bookList;
    vector<User*> userList;

    void clearAll();

public:
    Library();
    ~Library();

    void addNewBook(Book* b);
    bool deleteBook(string barcode);

    void addUser(User* u);
    bool deleteUser(string uid);

    Book* findBookByBarcode(string bar);
    User* findUserById(string uid);

    void showAllBooks() const;
    void showAllUsers() const;

    // ---------- 数据持久化 ----------
    bool loadAll();          // 从 books.dat / users.dat / records.dat 读入；返回 false 表示三个文件都不存在
    void saveAll() const;    // 把内存里的数据写回这三个文件
    void initDefaultData();  // 首次运行时写入的示例数据
};
