#include "rice.hpp"

Rice::Rice(vector<cv::Point>& contour, bool op_endpoint, int accuracy, QObject *parent) : QObject(parent)
{
    //存储轮廓点
    for(cv::Point p : contour){
        QPoint qp;
        qp.setX(p.x);
        qp.setY(p.y);
        contour_points.append(qp);
    }

    //RiceUtils::CounterclockwiseSortPoints(contour_points);//排序点集
    RiceUtils::CalEndPointerByDis(contour_points, endpoint, endpoint_index, 0.2);//计算端点


    //计算长宽度
    CalLength(accuracy);
    CalWidth();
    CalLengthLine();
    CalWidthLine();


    if(op_endpoint){
        RiceUtils::OptimizeEndpoint(length_points, contour_points, endpoint, endpoint_index, 50);//优化端点
        //重新计算长宽度
        CalLength(accuracy);
        CalWidth();
        CalLengthLine();
        CalWidthLine();
    }
}

void Rice::CalLength(int accuracy)
{
    //length = RiceUtils::CalLength(contour_points, endpoint_index[0], endpoint_index[1], length_points, accuracy);
    length = RiceUtils::CalLengthTest(contour_points, endpoint_index[0], endpoint_index[1], length_points, accuracy, cp1, cp2, length_vertical_points);
    for(int i=0;i<cp1.size();i++)
    {
        length_vertical_lines.append(new QPoint[2]);
        RiceUtils::CalExtendLine(cp1[i], cp2[i], (cp1[i]+cp2[i])/2, length_vertical_lines[i]);
    }
}

void Rice::CalWidth()
{
//    width =  RiceUtils::CalWidth(contour_points, endpoint_index[0], endpoint_index[1], length_points, width_points);
    width =  RiceUtils::CalWidthTest(contour_points, endpoint_index[0], endpoint_index[1], length_points, width_points, width_vertical_lines);
}

void Rice::CalLengthLine()
{
    length_line = RiceUtils::Distance(endpoint[0], endpoint[1]);
}

void Rice::CalWidthLine()
{
    RiceUtils::CalWidthLine(endpoint[0], endpoint[1], vertical_line);
    width_line = RiceUtils::CalWidthLine(contour_points, endpoint_index[0], endpoint_index[1], vertical_point);
}

Rice::~Rice(){
    for(int i=0;i<length_vertical_lines.length();i++)
    {
        delete length_vertical_lines[i];
    }
    length_vertical_lines.clear();

    for(int i=0;i<width_vertical_lines.length();i++)
    {
        delete width_vertical_lines[i];
    }
    width_vertical_lines.clear();
}
