#include "note.h"

Note::Note(QString id, QString title, QString content)
    : m_id(std::move(id))
    , m_title(std::move(title))
    , m_content(std::move(content))
    , m_createdAt(QDateTime::currentDateTime())
    , m_updatedAt(QDateTime::currentDateTime())
{
}

void Note::setTitle(const QString &title)
{
    m_title = title;
}

void Note::setContent(const QString &content)
{
    m_content = content;
}

void Note::touch()
{
    m_updatedAt = QDateTime::currentDateTime();
}

QJsonObject Note::toJson() const
{
    QJsonObject obj;
    obj["id"] = m_id;
    obj["title"] = m_title;
    obj["content"] = m_content;
    obj["createdAt"] = m_createdAt.toString(Qt::ISODate);
    obj["updatedAt"] = m_updatedAt.toString(Qt::ISODate);
    return obj;
}

Note Note::fromJson(const QJsonObject &obj)
{
    Note note;
    note.m_id = obj.value("id").toString();
    note.m_title = obj.value("title").toString();
    note.m_content = obj.value("content").toString();
    note.m_createdAt = QDateTime::fromString(obj.value("createdAt").toString(), Qt::ISODate);
    note.m_updatedAt = QDateTime::fromString(obj.value("updatedAt").toString(), Qt::ISODate);
    return note;
}
