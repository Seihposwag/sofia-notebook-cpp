#include "notebookmanager.h"

#include <QFile>
#include <QFileInfo>
#include <QDir>
#include <QJsonDocument>
#include <QJsonArray>
#include <QUuid>
#include <algorithm>

NotebookManager::NotebookManager(QString filePath)
    : m_filePath(std::move(filePath))
{
}

QString NotebookManager::generateId()
{
    // QUuid гарантирует уникальность идентификатора без внешних зависимостей.
    return QUuid::createUuid().toString(QUuid::WithoutBraces);
}

QVector<Note> NotebookManager::search(const QString &query) const
{
    if (query.trimmed().isEmpty()) {
        return m_notes;
    }

    QVector<Note> result;
    const QString needle = query.trimmed();

    for (const Note &note : m_notes) {
        if (note.title().contains(needle, Qt::CaseInsensitive) ||
            note.content().contains(needle, Qt::CaseInsensitive)) {
            result.append(note);
        }
    }
    return result;
}

QString NotebookManager::addNote(const QString &title, const QString &content)
{
    Note note(generateId(), title, content);
    m_notes.append(note);
    return note.id();
}

bool NotebookManager::updateNote(const QString &id, const QString &title, const QString &content)
{
    for (Note &note : m_notes) {
        if (note.id() == id) {
            note.setTitle(title);
            note.setContent(content);
            note.touch();
            return true;
        }
    }
    return false;
}

bool NotebookManager::removeNote(const QString &id)
{
    const auto it = std::find_if(m_notes.begin(), m_notes.end(),
                                  [&id](const Note &note) { return note.id() == id; });
    if (it == m_notes.end()) {
        return false;
    }
    m_notes.erase(it);
    return true;
}

const Note *NotebookManager::findById(const QString &id) const
{
    for (const Note &note : m_notes) {
        if (note.id() == id) {
            return &note;
        }
    }
    return nullptr;
}

bool NotebookManager::load()
{
    QFile file(m_filePath);
    if (!file.exists()) {
        // Файла ещё нет — это нормально при первом запуске приложения.
        return true;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return false;
    }

    const QByteArray data = file.readAll();
    file.close();

    QJsonParseError parseError{};
    const QJsonDocument doc = QJsonDocument::fromJson(data, &parseError);
    if (parseError.error != QJsonParseError::NoError || !doc.isArray()) {
        return false;
    }

    m_notes.clear();
    const QJsonArray array = doc.array();
    for (const QJsonValue &value : array) {
        if (value.isObject()) {
            m_notes.append(Note::fromJson(value.toObject()));
        }
    }
    return true;
}

bool NotebookManager::save() const
{
    // Гарантируем, что каталог для хранения данных существует.
    const QFileInfo info(m_filePath);
    const QDir dir = info.absoluteDir();
    if (!dir.exists()) {
        dir.mkpath(".");
    }

    QJsonArray array;
    for (const Note &note : m_notes) {
        array.append(note.toJson());
    }

    QFile file(m_filePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        return false;
    }

    const QJsonDocument doc(array);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();
    return true;
}
