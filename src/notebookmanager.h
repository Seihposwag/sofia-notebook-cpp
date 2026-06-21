#pragma once

#include <QVector>
#include <QString>

#include "note.h"

/**
 * @brief Класс NotebookManager управляет коллекцией записей:
 * добавление, изменение, удаление, поиск, а также чтение/запись
 * данных в JSON-файл на диске.
 *
 * Класс полностью отделён от графического интерфейса (UI), что
 * соответствует принципу разделения логики и представления.
 */
class NotebookManager
{
public:
    explicit NotebookManager(QString filePath);

    /// Возвращает все записи в порядке хранения.
    const QVector<Note> &notes() const { return m_notes; }

    /// Возвращает записи, заголовок или текст которых содержит query (без учёта регистра).
    QVector<Note> search(const QString &query) const;

    /// Добавляет новую запись и возвращает её сгенерированный идентификатор.
    QString addNote(const QString &title, const QString &content);

    /// Обновляет существующую запись по id. Возвращает false, если запись не найдена.
    bool updateNote(const QString &id, const QString &title, const QString &content);

    /// Удаляет запись по id. Возвращает false, если запись не найдена.
    bool removeNote(const QString &id);

    /// Возвращает указатель на запись по id или nullptr, если не найдена.
    const Note *findById(const QString &id) const;

    /// Загружает записи из JSON-файла. Возвращает false при ошибке чтения.
    bool load();

    /// Сохраняет записи в JSON-файл. Возвращает false при ошибке записи.
    bool save() const;

    int count() const { return m_notes.size(); }

private:
    QString m_filePath;
    QVector<Note> m_notes;

    static QString generateId();
};
