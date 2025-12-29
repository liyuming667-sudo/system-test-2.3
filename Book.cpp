#include "Book.h"
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QStringList>

// ===== Book 实现 =====
Book::Book(const std::string& isbn,
    const std::string& title,
    const std::string& author,
    const std::string& publisher,
    int publishYear,
    const std::string& category,
    int stock)
    : isbn_(isbn),
    title_(title),
    author_(author),
    publisher_(publisher),
    publishYear_(publishYear),
    category_(category),
    stock_(stock)
{
}

const std::string& Book::isbn() const { return isbn_; }
const std::string& Book::title() const { return title_; }
const std::string& Book::author() const { return author_; }
const std::string& Book::publisher() const { return publisher_; }
int Book::publishYear() const { return publishYear_; }
const std::string& Book::category() const { return category_; }
int Book::stock() const { return stock_; }

bool Book::canBorrow() const { return stock_ > 0; }

bool Book::borrowOne() {
    if (stock_ <= 0) return false;
    --stock_;
    return true;
}

void Book::returnOne() {
    ++stock_;
}

// ===== BookListDialog 实现 (新增) =====
BookListDialog::BookListDialog(const std::vector<Book>& books, QWidget* parent)
    : QDialog(parent), books_(books)
{
    setWindowTitle("图书列表");
    resize(900, 500);
    initUI();
    loadData();
}

void BookListDialog::initUI() {
    auto* layout = new QVBoxLayout(this);
    table_ = new QTableWidget(this);
    table_->setColumnCount(7);
    table_->setHorizontalHeaderLabels({
        "ISBN", "书名", "作者", "出版社", "年份", "类别", "库存"
        });
    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);
    layout->addWidget(table_);
}

void BookListDialog::loadData() {
    table_->setRowCount(static_cast<int>(books_.size()));
    int row = 0;
    for (const auto& b : books_) {
        table_->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(b.isbn())));
        table_->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(b.title())));
        table_->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(b.author())));
        table_->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(b.publisher())));
        table_->setItem(row, 4, new QTableWidgetItem(QString::number(b.publishYear())));
        table_->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(b.category())));
        table_->setItem(row, 6, new QTableWidgetItem(QString::number(b.stock())));
        ++row;
    }
}