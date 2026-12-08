#include "BorrowRecord.h"
#include "DateUtil.h"

BorrowRecord::BorrowRecord(Book* b, string bDate, string dDate)
{
    this->book = b;
    this->borrowDate = bDate;
    this->dueDate = dDate;
    this->returnDate = "";
    this->fine = 0.0;
}

Book*  BorrowRecord::getBook() const       { return book; }
string BorrowRecord::getBorrowDate() const { return borrowDate; }
string BorrowRecord::getDueDate() const    { return dueDate; }
string BorrowRecord::getReturnDate() const { return returnDate; }
double BorrowRecord::getFine() const       { return fine; }
bool   BorrowRecord::isReturned() const    { return !returnDate.empty(); }

int BorrowRecord::overdueDays(const string& checkDate) const
{
    int d = daysBetween(dueDate, checkDate);   // 正数表示已经超过应还日期
    return d > 0 ? d : 0;
}

double BorrowRecord::calculateFine(const string& checkDate) const
{
    return overdueDays(checkDate) * FINE_PER_DAY;
}

void BorrowRecord::setReturnInfo(string rDate, double f)
{
    this->returnDate = rDate;
    this->fine = f;
}
