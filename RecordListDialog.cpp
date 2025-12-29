//
#include "RecordListDialog.h"
#include <QVBoxLayout>
#include <QTableWidget>
#include <QHeaderView>
#include <QStringList>

RecordListDialog::RecordListDialog(const std::vector<BorrowRecord>& records, QWidget* parent)
    : QDialog(parent), records_(records)
{
    setWindowTitle("借阅记录列表");
    resize(800, 450);
    initUI();
    loadData();
}

RecordListDialog::~RecordListDialog() {}

void RecordListDialog::initUI() {
    auto* layout = new QVBoxLayout(this);

    table_ = new QTableWidget(this);
    table_->setColumnCount(5);
    table_->setHorizontalHeaderLabels({
        "记录ID", "用户账号", "图书ISBN", "借阅时间", "状态"
        });

    table_->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table_->setSelectionBehavior(QAbstractItemView::SelectRows);
    table_->setSelectionMode(QAbstractItemView::SingleSelection);

    layout->addWidget(table_);
}

void RecordListDialog::loadData() {
    table_->setRowCount(static_cast<int>(records_.size()));
    int row = 0;
    for (const auto& r : records_) {
        QString status = r.returned() ? "已归还" : "未归还";

        table_->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(r.id())));
        table_->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(r.username())));
        table_->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(r.isbn())));
        table_->setItem(row, 3, new QTableWidgetItem(r.borrowTime().toString("yyyy-MM-dd HH:mm:ss")));
        table_->setItem(row, 4, new QTableWidgetItem(status));
        ++row;
    }
}