#ifndef BOOKLISTDIALOG_H
#define BOOKLISTDIALOG_H

#include <QDialog>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHeaderView>
#include "LibraryManager.h" // 引用图书管理器

class BookListDialog : public QDialog
{
    Q_OBJECT

public:
    // 构造函数接收 LibraryManager 指针，以便读取数据
    explicit BookListDialog(LibraryManager* mgr, QWidget* parent = nullptr);
    ~BookListDialog();

private:
    // 界面初始化函数
    void initUI();
    // 数据加载函数
    void loadData();

    // 成员变量（报错中提示缺少的 table_ 就是在这里声明）
    QTableWidget* table_;
    LibraryManager* manager_; // 用于持有数据管理器的指针
};

#endif // BOOKLISTDIALOG_H