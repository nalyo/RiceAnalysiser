#include "riceanalysis.hpp"

RiceAnalysis::RiceAnalysis(QString rice_file_name, QRect div_rect, float noise_rate, bool is_optimize_endpoint, QImage** imgs, QObject *parent) : QObject(parent)
{
    vector<vector<cv::Point>> contours;
    ROpencvUtils::RiceImageAnalysis(rice_file_name, div_rect, noise_rate, imgs, contours, roi);//分析图像

    if(contours.size() == 0)
        throw "no rice grains were detected";

    for(int i=0;i<(int)contours.size();i++)
    {
        if(contours[i].size() < 50) continue;
        avg_contour_points += contours[i].size();
        Rice* rice = new Rice(contours[i], is_optimize_endpoint, accuracy, this);//单粒米的信息
        rices.append(rice);
        rices_enable.append(true);
        length.append(rice->GetLength());
        width.append(rice->GetWidth());
        length_line.append(rice->GetLengthLine());
        width_line.append(rice->GetWidthLine());
    }
}

void RiceAnalysis::ReCalLengthAndWidth(const QVector<int>& limit_index)
{
    for(int i=0;i<rices.size();i++)
    {
        if(!acc_changed && !limit_index.contains(i)) continue;
        rices[i]->CalLength(accuracy);
        rices[i]->CalLengthLine();
        length[i] = rices[i]->GetLength();
        length_line[i] = rices[i]->GetLengthLine();
        rices[i]->CalWidth();
        rices[i]->CalWidthLine();
        width[i] = rices[i]->GetWidth();
        width_line[i] = rices[i]->GetWidthLine();
    }
    acc_changed = false;
}

RiceAnalysis::~RiceAnalysis()
{
}
