#pragma once

#include <QString>
#include <QDateTime>
#include <QJsonObject>

/**
 * @brief Класс Note описывает одну запись в записной книжке.
 *
 * Каждая запись хранит уникальный идентификатор, заголовок, текст,
 * а также даты создания и последнего изменения.
 */
class Note
{
public:
    Note() = default;
    Note(QString id, QString title, QString content);

    QString id() const { return m_id; }
    QString title() const { return m_title; }
    QString content() const { return m_content; }
    QDateTime createdAt() const { return m_createdAt; }
    QDateTime updatedAt() const { return m_updatedAt; }

    void setTitle(const QString &title);
    void setContent(const QString &content);

    /// Обновляет дату последнего изменения текущим моментом времени.
    void touch();

    /// Сериализация записи в JSON-объект для сохранения на диск.
    QJsonObject toJson() const;

    /// Десериализация записи из JSON-объекта, прочитанного с диска.
    static Note fromJson(const QJsonObject &obj);

private:
    QString m_id;
    QString m_title;
    QString m_content;
    QDateTime m_createdAt;
    QDateTime m_updatedAt;
};
