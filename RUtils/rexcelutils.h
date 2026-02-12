#ifndef REXCELUTILS_H
#define REXCELUTILS_H

#include <QVector>
#include <QtXlsx>

#include <RCore/rrect.hpp>

class RExcelUtils{
public:

    static void ExportDataAsExcel(const QVector<double>& rice_length,const QVector<double>& rice_width, const QVector<bool>& rices_enable, int decimal_num, QString file_name, double mm_p_p)
    {

        QXlsx::Document excel(file_name);

        QFile file(file_name);
        if(file.exists()) {
            QFile::setPermissions(file_name,QFile::ReadOther | QFile::WriteOther);
            QFile::remove(file_name);
        }

        excel.write("A1", "number");
        excel.write("B1", "length");
        excel.write("C1", "width");
        excel.write("D1", "length/width");
        for(int i=0;i<rice_length.size();i++)
        {
            excel.write("A" + QString::number(i+2), QString::number(i+1));
            if(!rices_enable[i]) {
                excel.write("B" + QString::number(i+2), "null");
                excel.write("C" + QString::number(i+2), "null");
                excel.write("D" + QString::number(i+2), "null");
            }else{
                excel.write("B" + QString::number(i+2), QString::number(rice_length[i]*mm_p_p, 'f', decimal_num));
                excel.write("C" + QString::number(i+2), QString::number(rice_width[i]*mm_p_p, 'f', decimal_num));
                excel.write("D" + QString::number(i+2), QString::number(rice_length[i]/rice_width[i], 'f', decimal_num));
            }
        }
        excel.save();
    }
};

#endif // REXCELUTILS_H
