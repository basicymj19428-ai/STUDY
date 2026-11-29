#include <QApplication>

//Qt Graphs 모듈의 클래스와 기능을 사용하기 위한 헤더
#include <QtGraphs>

//3차원 막대 그래프를 생성하고 제어하기 위한 헤더
#include <QtGraphsWidgets/q3dbarswidgetitem.h>

//Qt Widgets 애플리케이션을 실행하기 위한 QApplication 클래스 헤더
#include <QtWidgets/qapplication.h>

//프로그램의 진입점(argc : 명령줄 인수의 개수, argv : 명령줄 인수를 저장하는 문자열 배열)
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    QQuickWidget quickWidget;  //Qt Quick 콘텐트를 Qt Widgets 환경에서 표시하기 위한 위젯 객체 생성
    Q3DBarsWidgetItem bars;  //3차원 막대그래프 객체(인스턴스) 생성

    bars.setWidget(&quickWidget);  //3차원 막대그래프를 표시할 위젯으로 quickWidget을 지정

    //막대 그래프 위젯의 최소 크기를 설정(가로 256픽셀, 세로 256픽셀)
    bars.widget() -> setMinimumSize(QSize(256, 256));

    //행 축(z 축)의 데이터 표시 범위를 0번 부터 4번까지 설정(총 5개)
    bars.rowAxis() -> setRange(0, 4);

    //열 축(x 축)의 데이터 표시 범위를 0번 부터 4번까지 설정(총 5개)
    bars.columnAxis() -> setRange(0, 4);

    QBar3DSeries series;  //3차원 막대그래프의 데이터 시리즈 객체 생성

    QBarDataRow data;//막대 그래프에서 하나의 행에 해당하는 데이터 객체 생성

    //하나의 행에 5개의 막대 데이터를 순서대로 추가(각 실수 값은 막대의 높이인 y축값을 의미
    data << QBarDataItem(1.0f) << QBarDataItem(3.0f) << QBarDataItem(7.5f) << QBarDataItem(5.0f) << QBarDataItem(2.2f);

    //데이터 시리즈에 생성한 행 데이터를 추가
    series.dataProxy() -> addRow(data);

    //생성한 데이터 시리즈를 3차원 막대 그래프에 추가
    bars.addSeries(&series);

    //3차원 막대 그래프 위젯을 화면에 표시
    bars.widget() -> show();

    //Qt 이벤트 루프 실행
    return app.exec();
}
