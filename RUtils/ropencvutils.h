#ifndef ROPENCVUTILS_H
#define ROPENCVUTILS_H

#include <opencv2/core/core.hpp>
#include <opencv2/highgui/highgui.hpp>
#include <opencv2/imgproc/imgproc.hpp>

#include <QImage>
#include <QDebug>



enum IMGTYPE{
    ORI,
    GRAY,
    BINARY,
    CONTOUR
};

class ROpencvUtils{
public:

    static cv::Rect QRectToCvRect(const QRect& rect)
    {
        return cv::Rect(rect.x(), rect.y(), rect.width(), rect.height());
    }

    static QRect CvRectToQRect(const cv::Rect& rect)
    {
        return QRect(rect.x, rect.y, rect.width, rect.height);
    }

    static QRect QRectScale(const QRect& r,double rate)
    {
        return QRect(r.x()*rate, r.y()*rate, r.width()*rate, r.height()*rate);
    }

    static QImage* MatToQImage(const cv::Mat& mat)
    {

        // 8-bits unsigned, NO. OF CHANNELS = 1
        if(mat.type() == CV_8UC1)
        {
            QImage* image = new QImage(mat.cols, mat.rows, QImage::Format_Indexed8);
            // Set the color table (used to translate colour indexes to qRgb values)
            image->setColorCount(256);
            for(int i = 0; i < 256; i++)
            {
                image->setColor(i, qRgb(i, i, i));
            }
            // Copy input Mat
            uchar *pSrc = mat.data;
            for(int row = 0; row < mat.rows; row ++)
            {
                uchar *pDest = image->scanLine(row);
                memcpy(pDest, pSrc, mat.cols);
                pSrc += mat.step;
            }
            return image;
        }
        // 8-bits unsigned, NO. OF CHANNELS = 3
        else if(mat.type() == CV_8UC3)
        {
            // Copy input Mat
            uchar *pSrc = new uchar[mat.rows*mat.cols*mat.elemSize()];
            memcpy(pSrc, (char*)mat.data, mat.rows*mat.cols*mat.elemSize());
            // Create QImage with same dimensions as input Mat
            QImage * image = new QImage((const uchar*)pSrc, mat.cols, mat.rows, (int)mat.step, QImage::Format_RGB888);
            return image;
        }
        else if(mat.type() == CV_8UC4)
        {
            //qDebug() << "CV_8UC4";
            // Copy input Mat
            const uchar *pSrc = (const uchar*)mat.data;
            // Create QImage with same dimensions as input Mat
            QImage * image = new QImage(pSrc, mat.cols, mat.rows, (int)mat.step, QImage::Format_ARGB32);
            return image;
        }
        return new QImage;
    }

    static void RiceImageAnalysis(QString rice_file_name, QRect div_rect, float noise_rate, QImage** imgs, std::vector<std::vector<cv::Point>>& contours, QRect& rroi)
    {
        cv::Mat rice_mat, gray_mat, binary_mat_noise, binary_mat, binary_mat_cut, black_mat, contours_mat, black_mat_cut;

        //读取原图
        rice_mat = cv::imread(rice_file_name.toStdString(), 1);//读取图片
        //限制宽度为1600

        double img_rate = 1600.0/rice_mat.cols;
        resize(rice_mat, rice_mat, cv::Size(rice_mat.cols*img_rate, rice_mat.rows*img_rate), 0, 0, cv::INTER_LINEAR);

        imgs[ORI] = MatToQImage(rice_mat);

        //计算灰度图
        cvtColor(rice_mat, gray_mat, CV_BGR2GRAY);//灰度
        imgs[GRAY] = MatToQImage(gray_mat);

        //计算二极化图&去噪
        threshold(gray_mat, binary_mat_noise, 100, 255, CV_THRESH_BINARY);//二值化
        cv::Mat kernel = getStructuringElement(cv::MORPH_RECT, cv::Size(50*noise_rate+3, 50*noise_rate+3), cv::Point(-1, -1));
        morphologyEx(binary_mat_noise, binary_mat, cv::MORPH_OPEN, kernel, cv::Point(-1, -1));//去噪
        imgs[BINARY] = MatToQImage(binary_mat);

        //计算ROI,通过和截取图片取交集
        div_rect = QRectScale(div_rect, img_rate);
        cv::Rect roi = QRectToCvRect(div_rect) & cv::Rect(0, 0, rice_mat.cols, rice_mat.rows);
        rroi = CvRectToQRect(roi);

        black_mat = cv::Mat(binary_mat.size(), CV_8UC1);
        black_mat.setTo(0);
        black_mat_cut = cv::Mat(black_mat, roi);  //待移动的ROI
        qDebug() << "截取区域为：" << div_rect << " ROI为：" << CvRectToQRect(roi);

        cv::Mat(binary_mat, roi).copyTo(black_mat_cut);

        //取轮廓

        std::vector<cv::Vec4i> hierarchy;
        findContours(black_mat,contours,hierarchy,cv::RETR_TREE,CV_CHAIN_APPROX_NONE,cv::Point());

        contours_mat =cv::Mat::zeros(black_mat.size(),CV_8UC1);

        for(int i=0;i<(int)contours.size();i++)
        {
            drawContours(contours_mat,contours,i,cv::Scalar(255),1,8,hierarchy);
        }

//        cv::bitwise_not(contours_mat, contours_mat);

        imgs[CONTOUR] = MatToQImage(contours_mat);//轮廓图
    }

    static void DeNoise(cv::Mat rice_mat, float noise_rate, QImage*& denoise_img)
    {
        cv::Mat gray_mat, binary_mat_noise, binary_mat;
        //读取原图


        //计算灰度图
        cvtColor(rice_mat, gray_mat, CV_BGR2GRAY);//灰度

        //计算二极化图&去噪
        threshold(gray_mat, binary_mat_noise, 100, 255, CV_THRESH_BINARY);//二值化
        cv::Mat kernel = getStructuringElement(cv::MORPH_RECT, cv::Size(50*noise_rate+3, 50*noise_rate+3), cv::Point(-1, -1));
        morphologyEx(binary_mat_noise, binary_mat, cv::MORPH_OPEN, kernel, cv::Point(-1, -1));//去噪
        if(denoise_img) delete denoise_img;
        denoise_img = MatToQImage(binary_mat);
    }

};

#endif // ROPENCVUTILS_H
