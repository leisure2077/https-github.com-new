#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QFont>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      jokeFetcher(new JokeFetcher(this)),
      generateButton(new QPushButton("Generate Joke", this)),
      jokeDisplay(new QTextEdit(this)),
      statusLabel(new QLabel("Click 'Generate Joke' to get started!", this))
{
    setWindowTitle("Random Joke Generator");
    setGeometry(100, 100, 600, 400);

    setupUI();

    connect(generateButton, &QPushButton::clicked,
            this, &MainWindow::onGenerateClicked);
    connect(jokeFetcher, &JokeFetcher::jokeReceived,
            this, &MainWindow::onJokeReceived);
    connect(jokeFetcher, &JokeFetcher::errorOccurred,
            this, &MainWindow::onErrorOccurred);
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *layout = new QVBoxLayout(centralWidget);

    // Title
    QLabel *titleLabel = new QLabel("Random Joke Generator", this);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(16);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);
    layout->addWidget(titleLabel);

    // Joke Display
    jokeDisplay->setReadOnly(true);
    jokeDisplay->setPlaceholderText("Your joke will appear here...");
    QFont jokeFont = jokeDisplay->font();
    jokeFont.setPointSize(12);
    jokeDisplay->setFont(jokeFont);
    layout->addWidget(jokeDisplay);

    // Status Label
    statusLabel->setStyleSheet("color: gray;");
    layout->addWidget(statusLabel);

    // Button Layout
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    generateButton->setMinimumHeight(40);
    buttonLayout->addStretch();
    buttonLayout->addWidget(generateButton);
    buttonLayout->addStretch();
    layout->addLayout(buttonLayout);

    centralWidget->setLayout(layout);
    setCentralWidget(centralWidget);
}

void MainWindow::onGenerateClicked()
{
    statusLabel->setText("Loading joke...");
    jokeDisplay->clear();
    generateButton->setEnabled(false);
    jokeFetcher->fetchJoke();
}

void MainWindow::onJokeReceived(const QString &joke)
{
    jokeDisplay->setText(joke);
    statusLabel->setText("Joke loaded successfully!");
    generateButton->setEnabled(true);
}

void MainWindow::onErrorOccurred(const QString &error)
{
    jokeDisplay->setText("Error: " + error);
    statusLabel->setText("Failed to load joke. Try again.");
    generateButton->setEnabled(true);
}