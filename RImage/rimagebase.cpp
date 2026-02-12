#include "rimagebase.hpp"

RImageBase::RImageBase(QString rice_file_name, QRect div_rect, float noise_rate, bool is_optimize_endpoint, QWidget *parent) : QObject(parent)
  , riceanalysis(new RiceAnalysis(rice_file_name, div_rect, noise_rate, is_optimize_endpoint, this->imgs, this))
{
    rate = 0.8/imgs[ORI]->width()*parent->width();
    rate_limit = rate/2;
}

RSetting RImageBase::GetSetting()
{
    RSetting rsetting;
    rsetting.Move(pos);
    rsetting.SetRate(rate);
    rsetting.SetRateLimit(rate_limit);
    rsetting.SetAccuracy(riceanalysis->GetAccuracy());
    rsetting.SetEndPointRange(riceanalysis->GetEndpointRange());
    rsetting.SetImageType(img_type);
    rsetting.SetPixel(pixel);
    rsetting.SetRealLength(real_length);
    return rsetting;
}


void RImageBase::SetSetting(const RSetting& rs)
{
    pos = rs.Pos();
    rate = rs.GetRate();
    rate_limit = rs.GetRateLimit();
    riceanalysis->SetAccuracy(rs.GetAccuracy());
    riceanalysis->SetEndpointRange(rs.GetEndPointRange());
    img_type = rs.GetImageType();
    pixel = rs.GetPixel();
    real_length = rs.GetRealLength();
}

void RImageBase::SetPixel(const QPoint &sp1, const QPoint &sp2)
{
    pixel = abs(sp1.x() - sp2.x());
    scale_line[0] = sp1;
    if(real_length == 0)
        scale_line[1] = sp2;
    else
        scale_line[1] = QPoint(sp1.x() + pixel*10.0/real_length, sp1.y());
}

void RImageBase::SetRealLength(double rl)
{
    real_length = rl;
    scale_line[1] = QPoint(scale_line[0].x() + pixel*10.0/real_length, scale_line[0].y());
}

RImageBase::~RImageBase()
{
    for(int i=0;i<4;i++){
        delete imgs[i];
    }
}
