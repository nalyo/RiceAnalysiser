#include "rconsole.hpp"

RConsole::RConsole(QWidget *parent) : QTextBrowser(parent)
{

}

void RConsole::Log(QString info, INFOTYPE info_type)    //打印日志
{
    append("<font color=\""+ color[info_type] + "\">[" + QTime::currentTime().toString() + ']' + info_type_string[info_type] + info + "</font>" + '\n');
}
