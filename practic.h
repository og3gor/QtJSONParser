#ifndef PRACTIC_H
#define PRACTIC_H

#include <QMainWindow>
#include <QJsonDocument>
#include <QJsonParseError> //для отслеживания ошибок
#include <QFile> //для работы с файлами
#include <QFileDialog> //для вызова проводника и выбора файла
#include <QStandardItem> //ненужная для формирования ячеек
#include <QDebug>
#include "qcustomplot.h"
#include <time.h>
#include <string>
#include <QDate>
#include <QTime>


QT_BEGIN_NAMESPACE
namespace Ui { class Practic; }
QT_END_NAMESPACE

class Practic : public QMainWindow
{
    Q_OBJECT

public:
    Practic(QWidget *parent = nullptr);
    ~Practic();

private slots:
    void on_selecting_a_json_file_clicked();

    void on_Device_name_activated(const QString &argl);

    void on_Device_series_activated(const QString &argl);

    void on_Device_sensor_activated(const QString &argl);

    void on_Type_of_graph_activated(int index);

    void on_Starting_date_dateTimeChanged(const QDateTime &dateTime);

    void on_End_date_dateTimeChanged(const QDateTime &dateTime);

    void on_Averaging_the_graph_activated(int index);

    void on_Plotting_button_clicked();

    void on_Graph_1_stateChanged(int arg1);

    void on_Graph_2_stateChanged(int arg1);

    void on_Graph_3_stateChanged(int arg1);

private:
    Ui::Practic *ui;
    QJsonDocument doc; // для хранения документа в формате json
    QString val; //для хранения документа в формате QString
    QJsonParseError docError; // для вывода ошибок
    QString globPath; // для выбора пути файла

    QJsonDocument myDoc;
    QJsonObject myObj;

    QString fmt = "yyyy-MM-dd hh:mm:ss";

    QString Name; QString Series; QString Sensor; QString Date_start; QDateTime dt1; QString Date_finish; QDateTime dt2; //глобальные параметры
    int chart_type = 0;
    int calculating_graphs = 0;

    QString Name1; QString Series1; QString Sensor1; QString Date_start1; QDateTime dt11; QString Date_finish1; QDateTime dt21; //параметры первого графика
    int chart_type1 = 0;
    int calculating_graphs1 = 0;

    QString Name2; QString Series2; QString Sensor2; QString Date_start2; QDateTime dt12; QString Date_finish2; QDateTime dt22; //параметры второго графика
    int chart_type2 = 0;
    int calculating_graphs2 = 0;

    QString Name3; QString Series3; QString Sensor3; QString Date_start3; QDateTime dt13; QString Date_finish3; QDateTime dt23; //прааметры третьего графика
    int chart_type3 = 0;
    int calculating_graphs3 = 0;



    bool checking_the_time(QString Date_start, QString Date_finish); //проверка времени

    void print_graphic();
};
#endif // PRACTIC_H
