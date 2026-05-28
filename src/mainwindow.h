#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QTextEdit>
#include <QLabel>
#include "jokefetcher.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onGenerateClicked();
    void onJokeReceived(const QString &joke);
    void onErrorOccurred(const QString &error);

private:
    void setupUI();

    JokeFetcher *jokeFetcher;
    QPushButton *generateButton;
    QTextEdit *jokeDisplay;
    QLabel *statusLabel;
};

#endif // MAINWINDOW_H