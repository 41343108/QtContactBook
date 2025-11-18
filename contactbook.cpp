#include "contactbook.h"
#include "ui_contactbook.h"
#include <QTableWidgetItem>
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QFileDialog>
#include <QMessageBox>

QString mFilename = "D:/Datas/小鯊余/Desktop/Qt/contactbook.txt";

void Write(QString Filename, QString str)
{
    QFile mFile(Filename);

    if (!mFile.open(QFile::WriteOnly | QFile::Text)) {
        qDebug() << "could not open file for write";
        return;
    }

    QTextStream out(&mFile);
    out << str;

    mFile.flush();
    mFile.close();
}


ContactBook::ContactBook(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ContactBook)
{
    ui->setupUi(this);

    QStringList colTitles;

    ui->tableWidget->setColumnCount(4);
    colTitles<<QStringLiteral("學號")<<QStringLiteral("班級")<<QStringLiteral("姓名")<<QStringLiteral("電話");
    ui->tableWidget->setHorizontalHeaderLabels(colTitles);
}

ContactBook::~ContactBook()
{
    delete ui;
}

void ContactBook::on_pushButton_clicked()
{
    QTableWidgetItem *inputRow1, *inputRow2, *inputRow3, *inputRow4;

    inputRow1 = new QTableWidgetItem(ui->lineEdit->text());      // 學號
    inputRow2 = new QTableWidgetItem(ui->lineEdit_2->text());    // 班級
    inputRow3 = new QTableWidgetItem(ui->lineEdit_3->text());    // 姓名
    inputRow4 = new QTableWidgetItem(ui->lineEdit_4->text());    // 電話

    int rc = ui->tableWidget->rowCount();
    ui->tableWidget->insertRow(rc);

    ui->tableWidget->setItem(rc, 0, inputRow1);
    ui->tableWidget->setItem(rc, 1, inputRow2);
    ui->tableWidget->setItem(rc, 2, inputRow3);
    ui->tableWidget->setItem(rc, 3, inputRow4);

    ui->lineEdit->clear();
    ui->lineEdit_2->clear();
    ui->lineEdit_3->clear();
    ui->lineEdit_4->clear();
}


void ContactBook::on_pushButton_2_clicked()
{
    // 1. 檔案選擇視窗
    QString fileName = QFileDialog::getOpenFileName(
        this,
        "匯入檔案",
        ".",
        "文字檔 (*.txt);;所有檔案 (*.*)");

    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "錯誤", "無法開啟檔案");
        return;
    }

    QTextStream in(&file);

    ui->tableWidget->setRowCount(0);

    int row = 0;
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty())
            continue;

        QStringList fields = line.split(",", Qt::KeepEmptyParts);

        ui->tableWidget->insertRow(row);

        for (int col = 0; col < ui->tableWidget->columnCount() && col < fields.size(); ++col) {
            ui->tableWidget->setItem(row, col, new QTableWidgetItem(fields[col]));
        }

        row++;
    }

    file.close();
}

void ContactBook::on_pushButton_3_clicked()
{
    QString saveFile = "";

    mFilename=QFileDialog::getSaveFileName(this,"匯出存檔",".");

    for (int i = 0; i < ui->tableWidget->rowCount(); i++) {
        for (int j = 0; j < ui->tableWidget->columnCount(); j++) {
            saveFile += ui->tableWidget->item(i, j)->text() + ",";
        }
        saveFile += "\n";
    }

    Write(mFilename, saveFile);

}

void ContactBook::on_pushButton_4_clicked()
{
    close();
}
