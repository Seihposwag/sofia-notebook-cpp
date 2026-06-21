#include "mainwindow.h"

#include <QListWidget>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QSplitter>
#include <QWidget>
#include <QStatusBar>
#include <QCloseEvent>
#include <QMessageBox>
#include <QStandardPaths>
#include <QDir>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // Файл данных хранится в стандартном пользовательском каталоге приложения,
    // чтобы записи не терялись между перезапусками и не засоряли каталог сборки.
    const QString dataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    const QString filePath = QDir(dataDir).filePath("notes.json");

    m_manager = std::make_unique<NotebookManager>(filePath);
    if (!m_manager->load()) {
        QMessageBox::warning(this, tr("Ошибка загрузки"),
                              tr("Не удалось прочитать файл с записями:\n%1\n"
                                 "Приложение продолжит работу с пустой записной книжкой.")
                                  .arg(filePath));
    }

    setupUi();
    connectSignals();
    refreshList();
    setEditorEnabled(false);
    updateStatusBar();
}

MainWindow::~MainWindow() = default;

void MainWindow::setupUi()
{
    setWindowTitle(tr("Моя записная книжка"));
    resize(900, 560);

    auto *central = new QWidget(this);
    auto *rootLayout = new QHBoxLayout(central);

    // --- Левая панель: поиск + список записей ---
    auto *leftPanel = new QWidget(central);
    auto *leftLayout = new QVBoxLayout(leftPanel);

    m_searchEdit = new QLineEdit(leftPanel);
    m_searchEdit->setPlaceholderText(tr("Поиск по заголовку и тексту..."));

    m_listWidget = new QListWidget(leftPanel);

    leftLayout->addWidget(new QLabel(tr("Записи:"), leftPanel));
    leftLayout->addWidget(m_searchEdit);
    leftLayout->addWidget(m_listWidget, /*stretch=*/1);

    m_newButton = new QPushButton(tr("Новая запись"), leftPanel);
    leftLayout->addWidget(m_newButton);

    leftPanel->setLayout(leftLayout);

    // --- Правая панель: редактор записи ---
    auto *rightPanel = new QWidget(central);
    auto *rightLayout = new QVBoxLayout(rightPanel);

    rightLayout->addWidget(new QLabel(tr("Заголовок:"), rightPanel));
    m_titleEdit = new QLineEdit(rightPanel);
    rightLayout->addWidget(m_titleEdit);

    rightLayout->addWidget(new QLabel(tr("Текст записи:"), rightPanel));
    m_contentEdit = new QTextEdit(rightPanel);
    rightLayout->addWidget(m_contentEdit, /*stretch=*/1);

    m_dateLabel = new QLabel(rightPanel);
    m_dateLabel->setStyleSheet("color: gray;");
    rightLayout->addWidget(m_dateLabel);

    auto *buttonsLayout = new QHBoxLayout();
    m_saveButton = new QPushButton(tr("Сохранить"), rightPanel);
    m_deleteButton = new QPushButton(tr("Удалить"), rightPanel);
    buttonsLayout->addWidget(m_saveButton);
    buttonsLayout->addWidget(m_deleteButton);
    buttonsLayout->addStretch(1);
    rightLayout->addLayout(buttonsLayout);

    rightPanel->setLayout(rightLayout);

    // --- Разделитель между списком и редактором ---
    auto *splitter = new QSplitter(central);
    splitter->addWidget(leftPanel);
    splitter->addWidget(rightPanel);
    splitter->setStretchFactor(0, 1);
    splitter->setStretchFactor(1, 2);

    rootLayout->addWidget(splitter);
    central->setLayout(rootLayout);
    setCentralWidget(central);

    statusBar()->showMessage(tr("Готово"));
}

void MainWindow::connectSignals()
{
    connect(m_listWidget, &QListWidget::currentItemChanged,
            this, &MainWindow::onNoteSelected);
    connect(m_newButton, &QPushButton::clicked,
            this, &MainWindow::onNewNoteClicked);
    connect(m_saveButton, &QPushButton::clicked,
            this, &MainWindow::onSaveClicked);
    connect(m_deleteButton, &QPushButton::clicked,
            this, &MainWindow::onDeleteClicked);
    connect(m_searchEdit, &QLineEdit::textChanged,
            this, &MainWindow::onSearchTextChanged);
}

void MainWindow::refreshList(const QString &filter)
{
    m_listWidget->blockSignals(true);
    m_listWidget->clear();

    const QVector<Note> notes = filter.isEmpty() ? m_manager->notes()
                                                  : m_manager->search(filter);

    for (const Note &note : notes) {
        const QString title = note.title().isEmpty() ? tr("(без заголовка)") : note.title();
        auto *item = new QListWidgetItem(title, m_listWidget);
        item->setData(Qt::UserRole, note.id());
    }

    m_listWidget->blockSignals(false);
}

void MainWindow::clearEditor()
{
    m_currentNoteId.clear();
    m_titleEdit->clear();
    m_contentEdit->clear();
    m_dateLabel->clear();
    m_listWidget->clearSelection();
    m_listWidget->setCurrentItem(nullptr);
}

void MainWindow::setEditorEnabled(bool enabled)
{
    m_titleEdit->setEnabled(true);   // поля ввода всегда доступны — можно начать новую запись
    m_contentEdit->setEnabled(true);
    m_deleteButton->setEnabled(enabled); // удалять можно только существующую запись
}

void MainWindow::updateStatusBar()
{
    statusBar()->showMessage(tr("Всего записей: %1").arg(m_manager->count()));
}

void MainWindow::onNoteSelected(QListWidgetItem *current, QListWidgetItem * /*previous*/)
{
    if (!current) {
        setEditorEnabled(false);
        return;
    }

    const QString id = current->data(Qt::UserRole).toString();
    const Note *note = m_manager->findById(id);
    if (!note) {
        return;
    }

    m_currentNoteId = note->id();
    m_titleEdit->setText(note->title());
    m_contentEdit->setPlainText(note->content());
    m_dateLabel->setText(tr("Создано: %1   Изменено: %2")
                              .arg(note->createdAt().toString("dd.MM.yyyy HH:mm"))
                              .arg(note->updatedAt().toString("dd.MM.yyyy HH:mm")));

    setEditorEnabled(true);
}

void MainWindow::onNewNoteClicked()
{
    clearEditor();
    setEditorEnabled(false);
    m_titleEdit->setFocus();
}

void MainWindow::onSaveClicked()
{
    const QString title = m_titleEdit->text().trimmed();
    const QString content = m_contentEdit->toPlainText();

    if (title.isEmpty()) {
        QMessageBox::information(this, tr("Пустой заголовок"),
                                  tr("Пожалуйста, введите заголовок записи перед сохранением."));
        m_titleEdit->setFocus();
        return;
    }

    if (m_currentNoteId.isEmpty()) {
        // Новая запись.
        m_currentNoteId = m_manager->addNote(title, content);
    } else {
        // Обновление существующей записи.
        m_manager->updateNote(m_currentNoteId, title, content);
    }

    if (!m_manager->save()) {
        QMessageBox::critical(this, tr("Ошибка сохранения"),
                               tr("Не удалось записать данные на диск."));
        return;
    }

    refreshList(m_searchEdit->text());
    updateStatusBar();
    statusBar()->showMessage(tr("Запись сохранена"), 3000);
}

void MainWindow::onDeleteClicked()
{
    if (m_currentNoteId.isEmpty()) {
        return;
    }

    const auto reply = QMessageBox::question(
        this, tr("Подтверждение удаления"),
        tr("Удалить выбранную запись? Это действие необратимо."),
        QMessageBox::Yes | QMessageBox::No);

    if (reply != QMessageBox::Yes) {
        return;
    }

    m_manager->removeNote(m_currentNoteId);
    m_manager->save();

    clearEditor();
    setEditorEnabled(false);
    refreshList(m_searchEdit->text());
    updateStatusBar();
    statusBar()->showMessage(tr("Запись удалена"), 3000);
}

void MainWindow::onSearchTextChanged(const QString &text)
{
    refreshList(text);
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    // Сохраняем данные на диск при закрытии окна, чтобы не потерять
    // изменения, если пользователь забыл нажать «Сохранить».
    m_manager->save();
    QMainWindow::closeEvent(event);
}
