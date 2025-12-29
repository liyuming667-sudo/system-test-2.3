#ifndef RECORDLISTDIALOG_H
#define RECORDLISTDIALOG_H

#include <QDialog>
#include <QTableWidget>
#include <vector>
#include "LibraryManager.h" // 确保这里面定义了 BorrowRecord

class RecordListDialog : public QDialog
{
    Q_OBJECT

public:
    // 构造函数声明
    explicit RecordListDialog(const std::vector<BorrowRecord>& records, QWidget* parent = nullptr);
    ~RecordListDialog();

private:
    // 成员函数声明
    void initUI();
    void loadData();

    // 成员变量声明
    QTableWidget* table_;
    std::vector<BorrowRecord> records_;
};

#endif // RECORDLISTDIALOG_H