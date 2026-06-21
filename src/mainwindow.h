#pragma once

#include <QMainWindow>
#include <memory>

#include "notebookmanager.h"

class QListWidget;
class QListWidgetItem;
class QLineEdit;
class QTextEdit;
class QPushButton;
class QLabel;
class QCloseEvent;

/**
 * @brief Главное окно приложения «Моя записная книжка».
 *
 * Окно разделено на две части:
 *  - слева: строка поиска и список всех записей;
 *  - справа: редактор выбранной записи (заголовок + текст)
 *    и кнопки управления (Новая запись / Сохранить / Удалить).
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onNoteSelected(QListWidgetItem *current, QListWidgetItem *previous);
    void onNewNoteClicked();
    void onSaveClicked();
    void onDeleteClicked();
    void onSearchTextChanged(const QString &text);

private:
    void setupUi();
    void connectSignals();
    void refreshList(const QString &filter = QString());
    void clearEditor();
    void setEditorEnabled(bool enabled);
    void updateStatusBar();

    std::unique_ptr<NotebookManager> m_manager;

    QListWidget *m_listWidget = nullptr;
    QLineEdit *m_searchEdit = nullptr;
    QLineEdit *m_titleEdit = nullptr;
    QTextEdit *m_contentEdit = nullptr;
    QPushButton *m_newButton = nullptr;
    QPushButton *m_saveButton = nullptr;
    QPushButton *m_deleteButton = nullptr;
    QLabel *m_dateLabel = nullptr;

    QString m_currentNoteId; ///< id записи, открытой в редакторе ("" — новая запись)
};
