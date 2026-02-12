#ifndef RCONSOLE_HPP
#define RCONSOLE_HPP

#include <QTextBrowser>
#include <QTime>

#include "RUtils/riceutils.h"

using ::INFOTYPE;
using ::info_type_string;

class RConsole : public QTextBrowser
{
    Q_OBJECT
public:
    explicit RConsole(QWidget *parent = nullptr);
    void Log(QString info, INFOTYPE info_type);
private:

signals:

};

#endif // RCONSOLE_HPP
