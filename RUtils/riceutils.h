#ifndef RICEUTILS_HPP
#define RICEUTILS_HPP


#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

#include <QPoint>
#include <QVector>
#include <QQueue>

#include "RCore/rrect.hpp"
#include "ropencvutils.h"

#include <QDebug>

#define eps 1e-8

enum Slope{
    SZERO,
    SINFINITE,
    SELSE
};

enum INFOTYPE{
    LOGINFO,
    LOGERROR,
    LOGWARNING
};

static QString info_type_string[] = {"[info]", "[error]", "[warning]"};
static QString color[] = {"black","red", "yellow"};

struct DetPoint{
    double det;
    int index;
};

struct VerticalPoint{
    double dis, slope_diff;
    int index;
};

class RiceUtils
{
public:
    static bool CmpDet(DetPoint& det_a, DetPoint& det_b){
        return det_a.det > det_b.det;
    }

    static bool CmpVer(VerticalPoint& ver_a, VerticalPoint& ver_b){
        return ver_a.slope_diff < ver_b.slope_diff;
    }

    static bool CmpVerDis(VerticalPoint& ver_a, VerticalPoint& ver_b){
        return ver_a.dis < ver_b.dis;
    }

    static bool DoubleEquals(double a, double b)
    {
        return (a-b < eps) && (a-b > -eps);
    }

    static double Distance(const QPoint& a, const QPoint& b) { //求两点间距离
         double dis;
         double x, y;
         x = a.x() - b.x();
         y = a.y() - b.y();
         dis = sqrt((x * x + y * y));
         return dis;
     }

    static double DisFromPointToLine(double k, double b,const QPoint& p)    //点到直线距离
    {
        return std::abs(k*p.x()-p.y()+b)/std::sqrt(pow(k, 2)+1);
    }

    static double PolygonArea(std::vector<cv::Point>& vPoints){    //求多边形面积
        double area = 0;
        int size = vPoints.size();
        area += vPoints[size-1].x*vPoints[0].y - vPoints[0].x*vPoints[size-1].y;
        for(int i=1;i<size;i++)
        {
            area += vPoints[i-1].x*vPoints[i].y - vPoints[i].x*vPoints[i-1].y;
        }
        return area;
    }

    static void CounterclockwiseSortPoints(QVector<QPoint>& vPoints)    //排序点集
    {
        int cnt = vPoints.size();
        if (cnt < 3)
            return;

        //计算中心
        QPoint center(0, 0);
        for (int i = 0; i < cnt; i++)
            center += vPoints[i];
        center /= cnt;

        //若点a大于点b,即点a在点b顺时针方向,返回true,否则返回false
        auto PointCmp = [](const QPoint &a, const QPoint &b, const QPoint& center) {
            if (a.x() >= 0 && b.x() < 0)
                return true;
            if (a.x() == 0 && b.x() == 0)
                return a.y() > b.y();
            //向量OA和向量OB的叉积
            float det = (a.x() - center.x()) * (b.y() - center.y()) - (b.x() - center.x()) * (a.y() - center.y());
            if (det < 0)
                return true;
            if (det > 0)
                return false;
            //向量OA和向量OB共线，以距离判断大小
            float d1 = (a.x() - center.x()) * (a.x() - center.x()) + (a.y() - center.y()) * (a.y() - center.y());
            float d2 = (b.x() - center.x()) * (b.x() - center.y()) + (b.y() - center.y()) * (b.y() - center.y());
            return d1 > d2;
        };

        //冒泡排序
        for (int i = 0; i < cnt - 1; i++)
            for (int j = 0; j < cnt - i - 1; j++)
                if (PointCmp(vPoints[j], vPoints[j + 1], center))
                    std::swap(vPoints[j], vPoints[j + 1]);

    }

    static void CalCur(const QVector<QPoint>& contour_points, QVector<DetPoint>& det_points, int start, int end){   //最优曲率计算
        if(start > end) end += contour_points.size();
        for(int i=start;i<=end;i++){
            int size = contour_points.size();
            double d1, d2;
            QPoint p, p1, p2;
            p = contour_points[i%size];
            p1 = contour_points[(i-size/16+size)%size];
            p2 = contour_points[(i+size/16+size)%size];
            d1 = Distance(p1, p2);
            if((p1.x() == p2.x() && p1.x() == p.x()) | (p1.y() == p2.y() && p1.y() == p.y())){
                d2 = 0;
            }else {
                double k = (p1.y() - p2.y())*1.0/(p1.x() - p2.x()), b = p1.y() - k*p1.x();
                d2 = std::abs(k*p.x()-p.y()+b)/std::sqrt(k*k+1);
            }
            det_points.push_back(DetPoint{d2/d1, i%size});
        }
    }

    static void CalEndPointerByDis(const QVector<QPoint>& contour_points, QPoint* endpoint, int* endpoint_index, double range) {   //通过最大距离计算端点
        int size = contour_points.size(), chose1 = 0, chose2 = 0;
        double dis = 0;
        for(int i=0;i<size;i++)
        {
            for(int j=0;j<size;j++)
            {
                double dis_t = Distance(contour_points[i], contour_points[j]);
                if(dis_t > dis)
                {
                    chose1 = i, chose2 = j, dis = dis_t;
                }
            }
        }


//        endpoint[0] = contour_points[chose1];
//        endpoint_index[0] = chose1;

//        endpoint[1] = contour_points[chose2];
//        endpoint_index[1] = chose2;

//        QVector<DetPoint> det_points;
//        CalCur(contour_points, det_points, (chose1+size-int(size/4*range))%size, (chose1+int(size/4*range))%size);
//        std::sort(det_points.begin(),det_points.end(), CmpDet);
//        endpoint[0] = contour_points[det_points[0].index];
//        endpoint_index[0] = det_points[0].index;
//        det_points.clear();
//        CalCur(contour_points, det_points, (chose2+size-int(size/4*range))%size, (chose2+int(size/4*range))%size);
//        std::sort(det_points.begin(),det_points.end(), CmpDet);
//        endpoint[1] = contour_points[det_points[0].index];
//        endpoint_index[1] = det_points[0].index;

        endpoint[0] = contour_points[chose1];
        endpoint_index[0] = chose1;
        endpoint[1] = contour_points[chose2];
        endpoint_index[1] = chose2;

        if(endpoint[0].x() > endpoint[1].x()) {
            std::swap(endpoint[0], endpoint[1]);
            std::swap(endpoint_index[0], endpoint_index[1]);
        }
    }

    static void CalWidthLine(QPoint p1, QPoint p2, QPoint* vertical_line){   //按直线计算时的宽度线

        QPoint center = (p1 + p2)/2;
        double k = -1.0/((p1.y() - p2.y())*1.0/(p1.x() - p2.x())), b = center.y() - k*center.x(),
                l = RiceUtils::Distance(p1, p2), x1 = center.x()+std::sqrt(l*l/(4*k*k+4)), x2 = center.x()-std::sqrt(l*l/(4*k*k+4)),
                y1 = x1*k + b, y2 = x2*k+b;
        vertical_line[0] = QPoint(x1, y1);
        vertical_line[1] = QPoint(x2, y2);
    }

    static void CalExtendLine(QPoint p1, QPoint p2,QPoint center, QPoint* vertical_line){   //按直线计算时的宽度线
        double k = ((p1.y() - p2.y())*1.0/(p1.x() - p2.x())), b = center.y() - k*center.x(),
                l = 2*RiceUtils::Distance(p1, p2), x1 = center.x()+std::sqrt(l*l/(4*k*k+4)), x2 = center.x()-std::sqrt(l*l/(4*k*k+4)),
                y1 = x1*k + b, y2 = x2*k+b;
        vertical_line[0] = QPoint(x1, y1);
        vertical_line[1] = QPoint(x2, y2);
    }

    static int CalVerticalBySlope(const QVector<QPoint>& contour_points, QPoint pk, double k, int start, int end, Slope mod)   //计算垂直点
    {
        if(start > end) end += contour_points.size();
        int size = contour_points.size(), in = 0;
        double dis = INT_MAX;
        if(start > end) end += contour_points.size();

        if(mod == SZERO){   //
            for(int i=start;i<end;i++){
                double dis_t = std::abs(contour_points[i%size].x()-pk.x());
                if(dis_t < dis){
                    dis = dis_t;
                    in = i%size;
                }
            }
        }else if(mod == SINFINITE){
            for(int i=start;i<end;i++){
                double dis_t = std::abs(contour_points[i%size].y()-pk.y());
                if(dis_t < dis){
                    dis = dis_t;
                    in = i%size;
                }
            }
        }else{
            double b = pk.y() + (1.0/k)*pk.x();
            for(int i=start;i<end;i++){

//                if(contour_points[i%size].x() == pk.x()) continue;
//                double dis_t = std::abs((contour_points[i%size].y()-pk.y())*1.0/(contour_points[i%size].x()-pk.x())*k + 1);
                double dis_t = DisFromPointToLine(-1.0/k, b, contour_points[i%size]);
                if(dis_t < dis){
                    dis = dis_t;
                    in = i%size;
                }
            }
        }
        return in;

    }

    static int CalVerticalBySlopeAndDis(const QVector<QPoint>& contour_points, QPoint pk, double k, int start, int end, Slope mod)   //计算垂直点
    {

        int size = contour_points.size();
        double slope_dis_t = INT_MAX, dis_t = INT_MAX;
        if(start > end) end += contour_points.size();

        if(mod == SZERO){   //
            int in;
            for(int i=start;i<end;i++){
                    double slope_diff = std::abs(contour_points[i%size].x()-pk.x()), dis = Distance(contour_points[i%size], pk);
                    if(DoubleEquals(slope_diff, 0) && dis < dis_t){
                        slope_dis_t = slope_diff;
                        dis_t = dis;
                        in = i%size;
                    }
            }
            return in;
        }else if(mod == SINFINITE){
            int in;
            for(int i=start;i<end;i++){
                    double slope_diff = std::abs(contour_points[i%size].y()-pk.y()), dis = Distance(contour_points[i%size], pk);
                    if(DoubleEquals(slope_diff, 0) && dis < dis_t){
                        slope_dis_t = slope_diff;
                        dis_t = dis;
                        in = i%size;
                    }
                }
            return in;
        }else{
            double b = pk.y() + (1.0/k)*pk.x();
            QVector<VerticalPoint> vs;
            for(int i=start;i<end;i++){
                double slope_diff = DisFromPointToLine(-1.0/k, b, contour_points[i%size]), dis = Distance(contour_points[i%size], pk);
                vs.append(VerticalPoint{dis, slope_diff, i%size});
            }
            std::sort(vs.begin(), vs.end(), CmpVer);
            std::sort(vs.begin(), vs.begin()+5, CmpVerDis);

            return vs[0].index;
        }
    }

    static double CalLength(const QVector<QPoint>& contour_points, int p1_index, int p2_index, QVector<QPoint>& length_points, int accuracy){
        length_points.clear();
        //两端点
        QPoint p1 = contour_points[p1_index], p2 = contour_points[p2_index], pre_point = p1;

        //两端点构成的直线
        double rice_len = 0, k, b, dx, dy;
        Slope mod;
        int dir = 1;

        //计算起点
        if(p1.x() > p2.x() || (abs(p1.x() - p2.x()) <= accuracy && p1.y() > p2.y())) {
            dir = -1;
        }

        if(p1.y() == p2.y()) {  //斜率为0
            mod = SZERO;
            k = 0, b = p1.y(), dx = abs(p1.x() - p2.x())*1.0/accuracy, dy = 0;
        }else if(abs(p1.x() - p2.x()) <= accuracy) {    //斜率为无穷大
            mod = SINFINITE;
            k = 0, b = p1.x(), dx = 0, dy = abs(p1.y()-p2.y())*1.0/accuracy;
        }else { //其他
            mod = SELSE;
            k = (p1.y() - p2.y())*1.0/(p1.x() - p2.x()), b = p1.y() - k*p1.x(), dx = abs(p1.x() - p2.x())*1.0/accuracy, dy = dx*k;
        }

        for(int i=1;i<accuracy;i++){

            QPoint dp = QPoint(p1.x()+i*dx*dir, p1.y()+i*dy*dir);
            //qDebug() << dp;
            //计算单边的垂直点
            QPoint chosen_p1 = contour_points[CalVerticalBySlope(contour_points, dp, k, p1_index, p2_index, mod)];
            QPoint chosen_p2 = contour_points[CalVerticalBySlope(contour_points, dp, k, p2_index, p1_index, mod)];

            //QPoint(536,392)
            //qDebug() << chosen_p1 << " " << chosen_p2;

            //QPoint chosen_p2 = contour_points[CalVertical(contour_points, chosen_p1, k, p2_index, p1_index, mod)];
            //中心

            QPoint chosen_center = (chosen_p1+chosen_p2)/2;
            length_points.append(chosen_center);
            rice_len += Distance(pre_point, chosen_center);
            pre_point = chosen_center;
        }
        rice_len += Distance(pre_point, p2);

        return rice_len;
    }

    static double CalLengthTest(const QVector<QPoint>& contour_points, int p1_index, int p2_index, QVector<QPoint>& length_points, int accuracy, QVector<QPoint>& cp1, QVector<QPoint>& cp2
                                , QVector<QPoint>& length_vertical_points){
        cp1.clear();
        cp2.clear();
        length_points.clear();
        //两端点
        QPoint p1 = contour_points[p1_index], p2 = contour_points[p2_index], pre_point;
        pre_point = p1;

        //两端点构成的直线
        double rice_len = 0, k, b, dx, dy;
        Slope mod;
        int dir = 1;

        //计算起点
        if(p1.x() > p2.x()) dir = -1;


        if(p1.y() == p2.y()) {  //斜率为0
            mod = SZERO;
            k = 0, b = p1.y(), dx = abs(p1.x() - p2.x())*1.0/accuracy, dy = 0;
        }else if(p1.x() == p2.x()) {    //斜率为无穷大
            mod = SINFINITE;
            k = 0, b = p1.x(), dx = 0, dy = abs(p1.y()-p2.y())*1.0/accuracy;
        }else { //其他
            mod = SELSE;
            k = (p1.y() - p2.y())*1.0/(p1.x() - p2.x()), b = p1.y() - k*p1.x(), dx = abs(p1.x() - p2.x())*1.0/accuracy, dy = dx*k;
        }

        for(int i=1;i<accuracy;i++){
            QPoint dp = QPoint(p1.x()+i*dx*dir, p1.y()+i*dy*dir);
            length_vertical_points.append(dp);
            //计算单边的垂直点
            QPoint chosen_p1 = contour_points[CalVerticalBySlope(contour_points, dp, k, p1_index, p2_index, mod)];
            QPoint chosen_p2 = contour_points[CalVerticalBySlope(contour_points, dp, k, p2_index, p1_index, mod)];
            //中心

            cp1.append(chosen_p1);
            cp2.append(chosen_p2);

            QPoint chosen_center = (chosen_p1+chosen_p2)/2;
            length_points.append(chosen_center);
            rice_len += Distance(pre_point, chosen_center);
            pre_point = chosen_center;
        }
        return rice_len;
    }

    static double CalWidth(const QVector<QPoint>& contour_points, int p1_index, int p2_index,const QVector<QPoint>& length_points, QPoint* width_points)
    {
        QPoint p1 = contour_points[p1_index], p2 = contour_points[p2_index], pre_point;
        pre_point = p1;
        Slope mod;
        double rice_wid = 0;

        for(int i=0;i<length_points.size();i++)
        {
            double k = 0;
            if(pre_point.y() == length_points[i].y()) mod = SZERO;
            else if(pre_point.x() == length_points[i].x()) mod = SINFINITE;
            else {
                k  = (pre_point.y() - length_points[i].y())*1.0/(pre_point.x() - length_points[i].x());
                mod = SELSE;
            }
            QPoint chosen_p1 = contour_points[CalVerticalBySlope(contour_points, QPoint(pre_point+length_points[i])/2, k, p1_index, p2_index, mod)];
            QPoint chosen_p2 = contour_points[CalVerticalBySlope(contour_points, QPoint(pre_point+length_points[i])/2, k, p2_index, p1_index, mod)];
            double dis_t = Distance(chosen_p1, chosen_p2);
            if(dis_t > rice_wid){
                rice_wid = dis_t;
                width_points[0] = chosen_p1;
                width_points[1] = chosen_p2;
            }
            //此处有问题
            pre_point = length_points[i];
        }
        return rice_wid;
    }

    static double CalWidthTest(const QVector<QPoint>& contour_points, int p1_index, int p2_index,const QVector<QPoint>& length_points, QPoint* width_points
                               , QVector<QPoint*>& width_vertical_lines)
    {
        QPoint p1 = contour_points[p1_index], p2 = contour_points[p2_index], pre_point;
        pre_point = p1;
        Slope mod;
        double rice_wid = 0;

        for(int i=0;i<length_points.size();i++)
        {
            double k = 0;
            if(pre_point.y() == length_points[i].y()) mod = SZERO;
            else if(pre_point.x() == length_points[i].x()) mod = SINFINITE;
            else {
                k  = (pre_point.y() - length_points[i].y())*1.0/(pre_point.x() - length_points[i].x());
                mod = SELSE;
            }
            QPoint chosen_p1 = contour_points[CalVerticalBySlope(contour_points, QPoint(pre_point+length_points[i])/2, k, p1_index, p2_index, mod)];
            QPoint chosen_p2 = contour_points[CalVerticalBySlope(contour_points, QPoint(pre_point+length_points[i])/2, k, p2_index, p1_index, mod)];
            double dis_t = Distance(chosen_p1, chosen_p2);
            width_vertical_lines.append(new QPoint[2]{chosen_p1, chosen_p2});
            if(dis_t > rice_wid){
                rice_wid = dis_t;
                width_points[0] = chosen_p1;
                width_points[1] = chosen_p2;
            }
            pre_point = length_points[i];
        }


        double k = 0;
        if(pre_point.y() == p2.y()) mod = SZERO;
        else if(pre_point.x() == p2.x()) mod = SINFINITE;
        else {
            k  = (pre_point.y() - p2.y())*1.0/(pre_point.x() - p2.x());
            mod = SELSE;
        }
        QPoint chosen_p1 = contour_points[CalVerticalBySlope(contour_points, QPoint(pre_point+p2)/2, k, p1_index, p2_index, mod)];
        QPoint chosen_p2 = contour_points[CalVerticalBySlope(contour_points, QPoint(pre_point+p2)/2, k, p2_index, p1_index, mod)];
        width_vertical_lines.append(new QPoint[2]{chosen_p1, chosen_p2});

        return rice_wid;
    }

    static double CalWidthLine(const QVector<QPoint>& contour_points, int p1_index, int p2_index, QPoint* vertical_point)
    {
        QPoint p1 = contour_points[p1_index], p2 = contour_points[p2_index];
        Slope mod;
        double k = 0;
        if(p1.y() == p2.y()) mod = SZERO;
        else if(p1.x() == p2.x()) mod = SINFINITE;
        else {
            k  = (p1.y() - p2.y())*1.0/(p1.x() - p2.x());
            mod = SELSE;
        }
        vertical_point[0] = contour_points[CalVerticalBySlope(contour_points, QPoint(p1+p2)/2, k, p1_index, p2_index, mod)];
        vertical_point[1] = contour_points[CalVerticalBySlope(contour_points, QPoint(p1+p2)/2, k, p2_index, p1_index, mod)];
        return Distance(vertical_point[0], vertical_point[1]);
    }

    static double CalAccumulationDis(const QVector<QPoint>& length_points)
    {
        QPoint p1 = length_points[0], p2 = length_points[length_points.size()-1];
        double dis = 0;
        //斜率取反
        if(p1.y() == p2.y()) {  //斜率为0
            for(int i=1;i<length_points.size()-1;i++){
                dis += abs(length_points[i].y());
            }
        }else if(p1.x() == p2.x()) {    //斜率为无穷大
            for(int i=1;i<length_points.size()-1;i++){
                dis += abs(length_points[i].x());
            }
        }else { //其他
            double k = (p1.y() - p2.y())*1.0/(p1.x() - p2.x()), b = p1.y() - k*p1.x();
            for(int i=1;i<length_points.size()-1;i++){
                dis += DisFromPointToLine(k, b, length_points[i]);
            }
        }

        return dis;
    }

    static void OptimizeEndpoint(const QVector<QPoint>& length_points, const QVector<QPoint>& contour_points, QPoint* endpoint, int* endpoint_index, double limit_dis)
    {
        QPoint p1 = length_points[0], p2 = length_points[length_points.size()-1], pre_point;
        pre_point = p1;

        double k;
        Slope mod;
        int dir = 1, ep1_in = endpoint_index[0], ep2_in = endpoint_index[1], size = contour_points.size();

        //计算起点
        if(p1.x() > p2.x()) dir = -1;


        //斜率取反
        if(p1.y() == p2.y()) {  //斜率为0
            mod = SINFINITE;
            k = 0;
        }else if(p1.x() == p2.x()) {    //斜率为无穷大
            mod = SZERO;
            k = 0;
        }else { //其他
            mod = SELSE;
            k = (p1.y() - p2.y())*1.0/(p1.x() - p2.x());
            k = -1.0/k;
        }

        double accumulation_dis = CalAccumulationDis(length_points);

        if(accumulation_dis < limit_dis){
            //第一个端点
            int cp1 = CalVerticalBySlope(contour_points, p1, k, (ep1_in+size-int(size/10))%size, (ep1_in+int(size/10))%size, mod);
            //第二个端点
            int cp2 = CalVerticalBySlope(contour_points, p2, k, (ep2_in+size-int(size/10))%size, (ep2_in+int(size/10))%size, mod);

            endpoint[0] = contour_points[cp1];
            endpoint_index[0] = cp1;
            endpoint[1] = contour_points[cp2];
            endpoint_index[1] = cp2;
            if(endpoint[0].x() > endpoint[1].x()) {
                std::swap(endpoint[0], endpoint[1]);
                std::swap(endpoint_index[0], endpoint_index[1]);
            }
        }
    }

    static RRect* RectangleDetection(std::vector<std::vector<cv::Point>>& contours){
        double area_diff = INT_MAX;
        QRect r;
        int size = contours.size(), in = 0;
        for(int i=0;i<size;i++)
        {
            double epsilon = 0.04 * cv::arcLength(contours[i], true);
            std::vector<cv::Point> approx;
            cv::approxPolyDP(contours[i], approx, epsilon, true);
                QRect r_t = ROpencvUtils::CvRectToQRect(cv::boundingRect(contours[i]));
                double area_t = std::fabs(PolygonArea(approx)-r_t.width()*r_t.height());
                if(area_t < area_diff){
                    area_diff = area_t;
                    r = r_t;
                    in = i;
                }
        }
        contours.erase(contours.begin()+in);
        return new RRect(r);
    }
};

#endif // RICEUTILS_HPP
