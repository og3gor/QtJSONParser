#include "practic.h"
#include "ui_practic.h"
#include <QMessageBox>

Practic::Practic(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Practic)
{
    ui->setupUi(this);
}

Practic::~Practic()
{
    delete ui;
}

void Practic::on_selecting_a_json_file_clicked()
{

    ui->Data_panel->clear();
    ui->Device_name->clear();
    ui->Device_series->clear();
    ui->Device_sensor->clear();
    QFile file;
    globPath = QFileDialog::getOpenFileName(nullptr, "", "C:\\ProjectQT\\1\\Practic","*.json");
    file.setFileName(globPath);
    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        val = file.readAll();
        doc = QJsonDocument::fromJson(QByteArray(file.readAll()),&docError);
    }
    file.close();

    /*QJsonDocument */myDoc = QJsonDocument::fromJson(val.toUtf8());
    /*QJsonObject */myObj = myDoc.object();

    if (myObj.isEmpty()) {
        ui->Data_panel->appendPlainText("object is empty");
    }
    else {
        ui->Data_panel->appendPlainText("the number of responses of the measuring device data:" + QString::number(myObj.size()));
        bool key_time = false;
        for (auto it = myObj.begin(); it != myObj.end(); it++) {
            QJsonValue value = myObj.value(QString(it.key()));
            QJsonObject item = value.toObject();
            QString uName = item.value(QString("uName")).toString();
            QString serial = item.value(QString("serial")).toString();
            QString Date = item.value(QString("Date")).toString();

            if (key_time == false ) {
                Date_start = Date;
                ui->Starting_date->setDisplayFormat(fmt);
                dt1 = QDateTime::fromString(Date_start, fmt);
                ui->Starting_date->setDateTime(dt1);
                key_time = true;
            }

            Date_finish = Date;
            ui->End_date->setDisplayFormat(fmt);
            dt2 = QDateTime::fromString(Date_finish, fmt);
            ui->End_date->setDateTime(dt2);



            QString measurement_device_response_data = "key: " + it.key().toUtf8() + " -> "+ "uName: " + uName + " -> " + "serial: " + serial + " -> " + "Date: " + Date;
            ui->Data_panel->appendPlainText(measurement_device_response_data);


            bool key = false;

            for(int i = 0; i < ui->Device_name->count(); i++) {
                if (ui->Device_name->itemText(i) == uName) {
                    key = true;
                    break;
                }
            }
            if (key == false) ui->Device_name->addItem(uName);

        }
    }
}

void Practic::on_Device_name_activated(const QString &argl)
{
    Name = argl;
    ui->Device_series->clear(); ui->Device_sensor->clear();
    for(auto it = myObj.begin(); it != myObj.end(); it++) {
        QJsonValue value = myObj.value(QString(it.key()));
        QJsonObject item = value.toObject();
        QString uName = item.value(QString("uName")).toString();
        QString serial = item.value(QString("serial")).toString();
        if (argl == uName) {
            bool key = false;
            for(int i = 0; i < ui->Device_series->count(); i++) {
                if (ui->Device_series->itemText(i) == serial) {
                    key = true;
                    break;
                }
            }
            if (key == false) ui->Device_series->addItem(serial);
        }
    }
}

void Practic::on_Device_series_activated(const QString &argl)
{
    Series = argl;
    ui->Device_sensor->clear();
    for(auto it = myObj.begin(); it != myObj.end(); it++) {
        QJsonValue value = myObj.value(QString(it.key()));
        QJsonObject item = value.toObject();
        QString uName = item.value(QString("uName")).toString();
        QString serial = item.value(QString("serial")).toString();
        if (uName == Name and  Series == argl) {
        QJsonObject temp = item.value(QString("data")).toObject();

        QString system_RSSI = temp.value(QString("system_RSSI")).toString();
        bool key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "system_RSSI") { key = true; break;} }
        if (!system_RSSI.isEmpty() and key == false) ui->Device_sensor->addItem("system_RSSI");


        //TCS34725 lux colorTempCT
        QString TCS34725_colorTempCT = temp.value(QString("TCS34725_colorTempCT")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "TCS34725_colorTempCT") { key = true; break;} }
        if (!TCS34725_colorTempCT.isEmpty() and key == false) ui->Device_sensor->addItem("TCS34725_colorTempCT");

        QString TCS34725_lux = temp.value(QString("TCS34725_lux")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "TCS34725_lux") { key = true; break;} }
        if (!TCS34725_lux.isEmpty() and key == false) ui->Device_sensor->addItem("TCS34725_lux");

        //BH1750 lux blinc% blinkmax blinkmin
        QString BH1750_lux = temp.value(QString("BH1750_lux")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "BH1750_lux") { key = true; break;} }
        if (!BH1750_lux.isEmpty() and key == false) ui->Device_sensor->addItem("BH1750_lux");

        QString BH1750_blinkmin = temp.value(QString("BH1750_blinkmin")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "BH1750_blinkmin") { key = true; break;} }
        if (!BH1750_blinkmin.isEmpty() and key == false) ui->Device_sensor->addItem("BH1750_blinkmin");

        QString BH1750_blinkmax = temp.value(QString("BH1750_blinkmax")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "BH1750_blinkmax") { key = true; break;} }
        if (!BH1750_blinkmax.isEmpty() and key == false) ui->Device_sensor->addItem("BH1750_blinkmax");

        QString BH1750_blink = temp.value(QString("BH1750_blink")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "BH1750_blink") { key = true; break;} }
        if (!BH1750_blink.isEmpty() and key == false) ui->Device_sensor->addItem("BH1750_blink");

        //AM2321 tmep humidity
        QString AM2321_temp = temp.value(QString("AM2321_temp")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "AM2321_temp") { key = true; break;} }
        if (!AM2321_temp.isEmpty() and key == false) ui->Device_sensor->addItem("AM2321_temp");

        QString AM2321_humidity = temp.value(QString("AM2321_humidity")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "AM2321_humidity") { key = true; break;} }
        if (!AM2321_humidity.isEmpty() and key == false) ui->Device_sensor->addItem("AM2321_humidity");

        //BME280 temp pressure humidity
        QString BME280_temp = temp.value(QString("BME280_temp")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "BME280_temp") { key = true; break;} }
        if (!BME280_temp.isEmpty() and key == false) ui->Device_sensor->addItem("BME280_temp");

        QString BME280_humidity = temp.value(QString("BME280_humidity")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "BME280_humidity") { key = true; break;} }
        if (!BME280_humidity.isEmpty() and key == false) ui->Device_sensor->addItem("BME280_humidity");

        QString BME280_pressure = temp.value(QString("BME280_pressure")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "BME280_pressure") { key = true; break;} }
        if (!BME280_pressure.isEmpty() and key == false) ui->Device_sensor->addItem("BME280_pressure");

        //BMP280 temp pressure
        QString weather_temp = temp.value(QString("weather_temp")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "weather_temp") { key = true; break;} }
        if (!weather_temp.isEmpty() and key == false) ui->Device_sensor->addItem("weather_temp");

        QString weather_pressure = temp.value(QString("weather_pressure")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "weather_pressure") { key = true; break;} }
        if (!weather_pressure.isEmpty() and key == false) ui->Device_sensor->addItem("weather_pressure");

        //DS18B20 onli temp
        QString DS18B20_temp = temp.value(QString("DS18B20_temp")).toString();
        key = false;
        for(int i = 0; i < ui->Device_sensor->count(); i++){ if (ui->Device_sensor->itemText(i) == "DS18B20_temp") { key = true; break;} }
        if (!DS18B20_temp.isEmpty() and key == false) ui->Device_sensor->addItem("DS18B20_temp");
        }
    }
}

void Practic::on_Device_sensor_activated(const QString &argl)
{
    Sensor = argl;
}

void Practic::print_graphic(){
    ui->Graph->clearGraphs();
    if (ui->Plot_the_effective_temperature->isChecked() == 1){
        QSharedPointer<QCPAxisTickerText> textTicker(new QCPAxisTickerText);
        textTicker->addTick(30, "very hot");
        textTicker->addTick(24, "hot");
        textTicker->addTick(18, "warm");
        textTicker->addTick(12, "moderately\nwarm");
        textTicker->addTick(6, "chilly");
        textTicker->addTick(-12, "coldly");
        textTicker->addTick(-24, "very cold");
        textTicker->addTick(-30, "extremely\ncold");
        ui->Graph->yAxis->setTicker(textTicker);
    }

     else if (ui->Plot_the_effective_temperature->isChecked() == 0){
        ui->Graph->yAxis->setTicker(QSharedPointer<QCPAxisTicker>(new QCPAxisTicker));
    }
    connect(ui->Graph->xAxis, SIGNAL(rangeChanged(QCPRange)), ui->Graph->xAxis2, SLOT(setRange(QCPRange)));
    connect(ui->Graph->yAxis, SIGNAL(rangeChanged(QCPRange)), ui->Graph->yAxis2, SLOT(setRange(QCPRange)));

    ui->Graph->setLocale(QLocale(QLocale::English, QLocale::UnitedKingdom));

    QSharedPointer<QCPAxisTickerDateTime> dateTicker(new QCPAxisTickerDateTime);
    dateTicker->setDateTimeFormat("hh:mm\n d.MMMM.yyyy");
    ui->Graph->xAxis->setTicker(dateTicker);

    ui->Graph->legend->setVisible(true);
    QFont legendFont = font();
    legendFont.setPointSize(8);
    ui->Graph->legend->setFont(legendFont);
    ui->Graph->legend->setBrush(QBrush(QColor(255,255,255,230)));

    ui->Graph->xAxis->setLabel("Date");
    ui->Graph->yAxis->setLabel("Values");

    double global_max_sens = -1000000, global_min_sens = 10000000;

    if (ui->Graph_1->isChecked() == 1) {
        ui->Graph->addGraph();
        ui->Graph->graph(0)->setPen(QPen(QColor(Qt::green)));
        ui->Graph->graph(0)->setName(Sensor1);
        int Q = 0; int dot = 0; int N = 0; int T = 0;
        bool key_time = false; int time_1; int time_2;
            for(auto it = myObj.begin(); it != myObj.end(); it++) {
                QJsonValue value = myObj.value(QString(it.key()));
                QJsonObject item = value.toObject();
                QString uName = item.value(QString("uName")).toString();
                QString serial = item.value(QString("serial")).toString();
                QString Date = item.value(QString("Date")).toString();//дата время
                if (Date == Date_start1) key_time = true;
                if (Date == Date_finish1) key_time = false;

                if (uName == Name1 and serial == Series1 and key_time == true) {
                    Q++;
                }
                if (uName == Name1 and serial == Series1 and key_time == true) {
                    time_1 = (Date.at(11) + Date[12]).toInt();
                    if (time_1 != time_2){
                    time_2 = time_1;
                    N++;
                    }
                }
            }
            dot = Q/N; //столько точек в час
            if (calculating_graphs1 == 0) { T = Q; }
            if (calculating_graphs1 == 1) { T = N; }
            if (calculating_graphs1 == 2) { T = N/3; dot = dot * 3; }
            if (calculating_graphs1 == 3 or calculating_graphs1 == 4) { T = N/24; dot = dot * 24; }

            double a = QDateTime::fromString(Date_start1, fmt).toTime_t(); double b = QDateTime::fromString(Date_finish1, fmt).toTime_t();
            int i = 0;
            QVector<QCPGraphData> timeData1(T);

            key_time = false; int count = 0; double meaning = 0;
            double max_sens = -1000000; double min_sens = 10000000; double now = 0;

            for(auto it = myObj.begin(); it != myObj.end(); it++) {
                QJsonValue value = myObj.value(QString(it.key()));
                QJsonObject item = value.toObject();
                QString uName = item.value(QString("uName")).toString();
                QString serial = item.value(QString("serial")).toString();
                QString Date = item.value(QString("Date")).toString(); //дата время

                if (Date == Date_start1) key_time = true;
                if (Date == Date_finish1) key_time = false;
                if(uName == Name1 and serial == Series1 and key_time == true) {
                QJsonObject temp = item.value(QString("data")).toObject();
                QString sens = temp.value(QString(Sensor1)).toString();
                now = QDateTime::fromString(Date, fmt).toTime_t();
                QString sens_humidity; double AT;

                if (ui->Plot_the_effective_temperature->isChecked() == 1){
                if (Sensor1 == "AM2321_temp") sens_humidity = temp.value(QString("AM2321_humidity")).toString();
                if (sens_humidity.isEmpty() and Sensor1 == "BME280_temp") sens_humidity = temp.value(QString("BME280_humidity")).toString();
                if (sens_humidity.isEmpty()) {ui->Data_panel->appendPlainText("problema, the humidity sensor is not found or the temperature sensor is not selected!"); break;}
                }

                if (ui->Plot_the_effective_temperature->isChecked() == 0){
                if (max_sens < sens.toDouble()) max_sens = sens.toDouble();
                if (min_sens > sens.toDouble()) min_sens = sens.toDouble();
                }

                if (ui->Plot_the_effective_temperature->isChecked() == 1){
                    AT = sens.toDouble() - 0.4 * (sens.toDouble() -10) * (1 - sens_humidity.toDouble() / 100);
                    if (max_sens < AT) max_sens = AT;
                    if (min_sens > AT) min_sens = AT;
                }
                if (global_max_sens < max_sens) global_max_sens = max_sens;
                if (global_min_sens > min_sens) global_min_sens = min_sens;

                if (calculating_graphs1 == 0) {
                timeData1[i].key = now;
                if (ui->Plot_the_effective_temperature->isChecked() == 0) timeData1[i].value = sens.toDouble();
                if (ui->Plot_the_effective_temperature->isChecked() == 1) timeData1[i].value = AT;
                i++;
                }

                else if (calculating_graphs1 != 0 and calculating_graphs1 != 4) {
                    if (ui->Plot_the_effective_temperature->isChecked() == 0) meaning += sens.toDouble();
                    if (ui->Plot_the_effective_temperature->isChecked() == 1) meaning += AT;
                    count++;
                    if (count == dot) {
                    timeData1[i].key = now;
                    timeData1[i].value = meaning/dot;
                    meaning = 0;
                    i++;
                    count = 0;
                    }
                }

                else if (calculating_graphs1 == 4) {
                    count++;
                     if (count == dot) {
                         timeData1[i].key = now;
                         timeData1[i].value = (max_sens + min_sens) / 2;
                         max_sens = -1000000;
                         min_sens = 1000000;
                         i++;
                         count = 0;
                     }
                }
                if(i == T) break;
                }
                if(chart_type1 == 1)
                ui->Graph->graph(0)->setLineStyle(QCPGraph::lsImpulse);
                if(chart_type1 == 2){
                    ui->Graph->graph(0)->setLineStyle(QCPGraph::lsNone);
                    ui->Graph->graph(0)->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssCircle,4));
                    }


                ui->Graph->xAxis->setRange(a, b);
                ui->Graph->yAxis->setRange(global_min_sens, global_max_sens);
    }
            ui->Graph->graph(0)->data()->set(timeData1);
    }

    if (ui->Graph_2->isChecked() == 1) {
        ui->Graph->addGraph();
        ui->Graph->graph(1)->setPen(QPen(QColor(Qt::red)));
        ui->Graph->graph(1)->setName(Sensor2);
        int Q = 0; int dot = 0; int N = 0; int T = 0;
        bool key_time = false; int time_1; int time_2;
            for(auto it = myObj.begin(); it != myObj.end(); it++) {
                QJsonValue value = myObj.value(QString(it.key()));
                QJsonObject item = value.toObject();
                QString uName = item.value(QString("uName")).toString();
                QString serial = item.value(QString("serial")).toString();
                QString Date = item.value(QString("Date")).toString();//дата время
                if (Date == Date_start2) key_time = true;
                if (Date == Date_finish2) key_time = false;

                if (uName == Name2 and serial == Series2 and key_time == true) {
                    Q++;
                }
                if (uName == Name2 and serial == Series2 and key_time == true) {
                    time_1 = (Date.at(11) + Date[12]).toInt();
                    if (time_1 != time_2){
                    time_2 = time_1;
                    N++;
                    }
                }
            }
            dot = Q/N;
            if (calculating_graphs2 == 0) { T = Q; }
            if (calculating_graphs2 == 1) { T = N; }
            if (calculating_graphs2 == 2) { T = N/3; dot = dot * 3; }
            if (calculating_graphs2 == 3 or calculating_graphs2 == 4) { T = N/24; dot = dot * 24; }

            double a = QDateTime::fromString(Date_start2, fmt).toTime_t(); double b = QDateTime::fromString(Date_finish2, fmt).toTime_t();
            int i = 0;
            QVector<QCPGraphData> timeData2(T);

            key_time = false; int count = 0; double meaning = 0;
            double max_sens = -1000000; double min_sens = 10000000; double now = 0;

            for(auto it = myObj.begin(); it != myObj.end(); it++) {
                QJsonValue value = myObj.value(QString(it.key()));
                QJsonObject item = value.toObject();
                QString uName = item.value(QString("uName")).toString();
                QString serial = item.value(QString("serial")).toString();
                QString Date = item.value(QString("Date")).toString();

                if (Date == Date_start2) key_time = true;
                if (Date == Date_finish2) key_time = false;
                if(uName == Name2 and serial == Series2 and key_time == true) {
                QJsonObject temp = item.value(QString("data")).toObject();
                QString sens = temp.value(QString(Sensor2)).toString();
                now = QDateTime::fromString(Date, fmt).toTime_t();
                QString sens_humidity; double AT;

                if (ui->Plot_the_effective_temperature->isChecked() == 1){
                if (Sensor1 == "AM2321_temp") sens_humidity = temp.value(QString("AM2321_humidity")).toString();
                if (sens_humidity.isEmpty() and Sensor1 == "BME280_temp") sens_humidity = temp.value(QString("BME280_humidity")).toString();
                if (sens_humidity.isEmpty()) {ui->Data_panel->appendPlainText("problema, the humidity sensor is not found or the temperature sensor is not selected!"); break;}
                }

                if (ui->Plot_the_effective_temperature->isChecked() == 0){
                if (max_sens < sens.toDouble()) max_sens = sens.toDouble();
                if (min_sens > sens.toDouble()) min_sens = sens.toDouble();
                }

                if (ui->Plot_the_effective_temperature->isChecked() == 1){
                    AT = sens.toDouble() - 0.4 * (sens.toDouble() -10) * (1 - sens_humidity.toDouble() / 100);
                    if (max_sens < AT) max_sens = AT;
                    if (min_sens > AT) min_sens = AT;
                }

                if (global_max_sens < max_sens) global_max_sens = max_sens;
                if (global_min_sens > min_sens) global_min_sens = min_sens;

                if (calculating_graphs2 == 0) {
                timeData2[i].key = now;
                if (ui->Plot_the_effective_temperature->isChecked() == 0) timeData2[i].value = sens.toDouble();
                if (ui->Plot_the_effective_temperature->isChecked() == 1) timeData2[i].value = AT;
                i++;
                }

                else if (calculating_graphs2 != 0 and calculating_graphs2 != 4) {
                    if (ui->Plot_the_effective_temperature->isChecked() == 0) meaning += sens.toDouble();
                    if (ui->Plot_the_effective_temperature->isChecked() == 1) meaning += AT;
                    count++;
                    if (count == dot) {
                    timeData2[i].key = now;
                    timeData2[i].value = meaning/dot;
                    meaning = 0;
                    i++;
                    count = 0;
                    }
                }

                else if (calculating_graphs2 == 4) {
                    count++;
                     if (count == dot) {
                         timeData2[i].key = now;
                         timeData2[i].value = (max_sens + min_sens) / 2;
                         max_sens = -10000000;
                         min_sens = 1000000;
                         i++;
                         count = 0;
                     }
                }
                if(i == T) break;
                }
                if(chart_type2 == 1)
                ui->Graph->graph(1)->setLineStyle(QCPGraph::lsImpulse);
                if(chart_type2 == 2){
                    ui->Graph->graph(1)->setLineStyle(QCPGraph::lsNone);
                    ui->Graph->graph(1)->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssCircle,4));
                    }

                ui->Graph->graph(1)->data()->set(timeData2);
                ui->Graph->xAxis->setRange(a, b);
                ui->Graph->yAxis->setRange(global_min_sens, global_max_sens);
    }
            ui->Graph->graph(1)->data()->set(timeData2);
    }

    if (ui->Graph_3->isChecked() == 1) {
        ui->Graph->addGraph();
        ui->Graph->graph(2)->setPen(QPen(QColor(Qt::blue)));
        ui->Graph->graph(2)->setName(Sensor3);
        int Q = 0; int dot = 0; int N = 0; int T = 0;
        bool key_time = false; int time_1; int time_2;
            for(auto it = myObj.begin(); it != myObj.end(); it++) {

                QJsonValue value = myObj.value(QString(it.key()));
                QJsonObject item = value.toObject();
                QString uName = item.value(QString("uName")).toString();
                QString serial = item.value(QString("serial")).toString();
                QString Date = item.value(QString("Date")).toString();
                if (Date == Date_start3) key_time = true;
                if (Date == Date_finish3) key_time = false;

                if (uName == Name3 and serial == Series3 and key_time == true) {
                    Q++;
                }
                if (uName == Name3 and serial == Series3 and key_time == true) {
                    time_1 = (Date.at(11) + Date[12]).toInt();
                    if (time_1 != time_2){
                    time_2 = time_1;
                    N++;
                    }
                }
            }
            dot = Q/N; //столько точек в час
            if (calculating_graphs3 == 0) { T = Q; }
            if (calculating_graphs3 == 1) { T = N; }
            if (calculating_graphs3 == 2) { T = N/3; dot = dot * 3; }
            if (calculating_graphs3 == 3 or calculating_graphs3 == 4) { T = N/24; dot = dot * 24; }

            double a = QDateTime::fromString(Date_start1, fmt).toTime_t(); double b = QDateTime::fromString(Date_finish1, fmt).toTime_t();

            int i = 0;
            QVector<QCPGraphData> timeData3(T);

            key_time = false; int count = 0; double meaning = 0;
            double max_sens = -1000000; double min_sens = 10000000; double now = 0;

            for(auto it = myObj.begin(); it != myObj.end(); it++) {
                QJsonValue value = myObj.value(QString(it.key()));
                QJsonObject item = value.toObject();
                QString uName = item.value(QString("uName")).toString();
                QString serial = item.value(QString("serial")).toString();
                QString Date = item.value(QString("Date")).toString();

                if (Date == Date_start3) key_time = true;
                if (Date == Date_finish3) key_time = false;
                if(uName == Name3 and serial == Series3 and key_time == true) {
                QJsonObject temp = item.value(QString("data")).toObject();
                QString sens = temp.value(QString(Sensor3)).toString();
                now = QDateTime::fromString(Date, fmt).toTime_t();
                QString sens_humidity; double AT;

                if (ui->Plot_the_effective_temperature->isChecked() == 1){
                if (Sensor3 == "AM2321_temp") sens_humidity = temp.value(QString("AM2321_humidity")).toString();
                if (sens_humidity.isEmpty() and Sensor3 == "BME280_temp") sens_humidity = temp.value(QString("BME280_humidity")).toString();
                if (sens_humidity.isEmpty()) {ui->Data_panel->appendPlainText("problema, the humidity sensor is not found or the temperature sensor is not selected!"); break;}
                }

                if (ui->Plot_the_effective_temperature->isChecked() == 0){
                if (max_sens < sens.toDouble()) max_sens = sens.toDouble();
                if (min_sens > sens.toDouble()) min_sens = sens.toDouble();
                }

                if (ui->Plot_the_effective_temperature->isChecked() == 1){
                    AT = sens.toDouble() - 0.4 * (sens.toDouble() -10) * (1 - sens_humidity.toDouble() / 100);
                    if (max_sens < AT) max_sens = AT;
                    if (min_sens > AT) min_sens = AT;
                }

                if (global_max_sens < max_sens) global_max_sens = max_sens;
                if (global_min_sens > min_sens) global_min_sens = min_sens;

                if (calculating_graphs3 == 0) {
                timeData3[i].key = now;
                if (ui->Plot_the_effective_temperature->isChecked() == 0) timeData3[i].value = sens.toDouble();
                if (ui->Plot_the_effective_temperature->isChecked() == 1) timeData3[i].value = AT;
                i++;
                }

                else if (calculating_graphs3 != 0 and calculating_graphs3 != 4) {
                    if (ui->Plot_the_effective_temperature->isChecked() == 0) meaning += sens.toDouble();
                    if (ui->Plot_the_effective_temperature->isChecked() == 1) meaning += AT;
                    count++;
                    if (count == dot) {
                    timeData3[i].key = now;
                    timeData3[i].value = meaning/dot;
                    meaning = 0;
                    i++;
                    count = 0;
                    }
                }

                else if (calculating_graphs3 == 4) {
                    count++;
                     if (count == dot) {
                         timeData3[i].key = now;
                         timeData3[i].value = (max_sens + min_sens) / 2;
                         max_sens = -1000000;
                         min_sens = 1000000;
                         i++;
                         count = 0;
                     }
                }
                if(i == T) break;
                }
                if(chart_type3 == 1)
                ui->Graph->graph(2)->setLineStyle(QCPGraph::lsImpulse);
                if(chart_type == 2){
                    ui->Graph->graph(2)->setLineStyle(QCPGraph::lsNone);
                    ui->Graph->graph(2)->setScatterStyle(QCPScatterStyle(QCPScatterStyle::ssCircle,4));
                    }
                ui->Graph->graph(2)->data()->set(timeData3);
                ui->Graph->xAxis->setRange(a, b);
                ui->Graph->yAxis->setRange(global_min_sens, global_max_sens);
    }
            ui->Graph->graph(2)->data()->set(timeData3);
    }
    ui->Graph->graph()->setAntialiased(false);
    ui->Graph->replot();
    ui->Graph->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom | QCP::iSelectPlottables);
}

void Practic::on_Type_of_graph_activated(int index)
{
    chart_type = index;
}

void Practic::on_Starting_date_dateTimeChanged(const QDateTime &dateTime)
{
    dt1 = dateTime;
    Date_start = dateTime.toString("yyyy-MM-dd hh:mm:ss");
}

void Practic::on_End_date_dateTimeChanged(const QDateTime &dateTime)
{
    dt2 = dateTime;
    Date_finish = dateTime.toString("yyyy-MM-dd hh:mm:ss");

}

bool Practic::checking_the_time(QString Date_start, QString Date_finish)
{
    bool key1 = false, key2 = false;
    for(auto it = myObj.begin(); it != myObj.end(); it++) {
        QJsonValue value = myObj.value(QString(it.key()));
        QJsonObject item = value.toObject();
        QString Date = item.value(QString("Date")).toString();
        if (Date_start == Date) key1 = true;
        if (Date_finish == Date) key2 = true;
    }
    if (key1 == true and key2 == true and dt1 <= dt2) return true;
    else return false;
}

void Practic::on_Averaging_the_graph_activated(int index)
{
    calculating_graphs = index;
}

void Practic::on_Plotting_button_clicked()
{
    if (checking_the_time(Date_start, Date_finish) == 0 and ui->Graph_1->isChecked() == 0 and ui->Graph_2->isChecked() == 0 and ui->Graph_3->isChecked() == 0){
        QString temp_Date_start, temp_Date_finish;
        int min_sec_Date_start = INT_MAX, min_sec_Date_finish = INT_MAX;
        for(auto it = myObj.begin(); it != myObj.end(); it++) {
            double now = 0;
            QJsonValue value = myObj.value(QString(it.key()));
            QJsonObject item = value.toObject();
            QString Date = item.value(QString("Date")).toString();
            now = QDateTime::fromString(Date, fmt).toTime_t();
            if (abs(dt1.toTime_t() - now) <= min_sec_Date_start) {
                min_sec_Date_start = abs(dt1.toTime_t() - now);
                temp_Date_start = Date;
            }
            if (abs(dt2.toTime_t() - now) <= min_sec_Date_finish) {
                min_sec_Date_finish = abs(dt2.toTime_t() - now);
                temp_Date_finish = Date;
            }
        }
        Date_start = temp_Date_start;
        ui->Starting_date->setDateTime(QDateTime::fromString(Date_start, fmt));
        Date_finish = temp_Date_finish;
        ui->End_date->setDateTime(QDateTime::fromString(Date_finish, fmt));
    }
    if(Name == NULL or Series == NULL or Sensor == NULL or Date_start == NULL or Date_finish == NULL or checking_the_time(Date_start,Date_finish) == false) QMessageBox::warning(this,tr("warning"), tr("please enter the data correctly"));
    else if((ui->Graph_2->isChecked() == 1 and ui->Graph_1->isChecked() == 0) or (ui->Graph_3->isChecked() == 1 and ui->Graph_2->isChecked() == 0) or (ui->Graph_3->isChecked() == 1 and ui->Graph_1->isChecked() == 0) or (ui->Graph_1->isChecked() == 0 and ui->Graph_2->isChecked() == 0 and ui->Graph_3->isChecked() == 0))
        QMessageBox::warning(this,tr("warning checkbox"), tr("please enter the data correctly"));
        else {
            ui->Graph->clearGraphs();
            print_graphic();
        }
}

void Practic::on_Graph_1_stateChanged(int arg1)
{
    if(arg1){
        if (checking_the_time(Date_start, Date_finish) == 0){
            QString temp_Date_start, temp_Date_finish;
            int min_sec_Date_start = INT_MAX, min_sec_Date_finish = INT_MAX;
            for(auto it = myObj.begin(); it != myObj.end(); it++) {
                double now = 0;
                QJsonValue value = myObj.value(QString(it.key()));
                QJsonObject item = value.toObject();
                QString Date = item.value(QString("Date")).toString();
                now = QDateTime::fromString(Date, fmt).toTime_t();
                if (abs(dt1.toTime_t() - now) <= min_sec_Date_start) {
                    min_sec_Date_start = abs(dt1.toTime_t() - now);
                    temp_Date_start = Date;
                }
                if (abs(dt2.toTime_t() - now) <= min_sec_Date_finish) {
                    min_sec_Date_finish = abs(dt2.toTime_t() - now);
                    temp_Date_finish = Date;
                }
            }
            Date_start = temp_Date_start;
            ui->Starting_date->setDateTime(QDateTime::fromString(Date_start, fmt));
            Date_finish = temp_Date_finish;
            ui->End_date->setDateTime(QDateTime::fromString(Date_finish, fmt));
            }
        Name1 = Name; Series1 = Series; Sensor1 = Sensor; Date_start1 = Date_start; dt11 = dt1; Date_finish1 = Date_finish; dt21 = dt1; chart_type1 = chart_type; calculating_graphs1 = calculating_graphs;
        ui->Data_panel->appendPlainText("save graph_1 -> Name: " + Name1 + " -> " + Series1 + " date: from " + Date_start1 + " to " + Date_finish1);
        }
    if(arg1 == 0){ ui->Data_panel->appendPlainText("empty graph_1");
        }
}

void Practic::on_Graph_2_stateChanged(int arg1)
{
    if(arg1){
        if (checking_the_time(Date_start, Date_finish) == 0){
            QString temp_Date_start, temp_Date_finish;
            int min_sec_Date_start = INT_MAX, min_sec_Date_finish = INT_MAX;
            for(auto it = myObj.begin(); it != myObj.end(); it++) {
                double now = 0;
                QJsonValue value = myObj.value(QString(it.key()));
                QJsonObject item = value.toObject();
                QString Date = item.value(QString("Date")).toString();
                now = QDateTime::fromString(Date, fmt).toTime_t();
                if (abs(dt1.toTime_t() - now) <= min_sec_Date_start) {
                    min_sec_Date_start = abs(dt1.toTime_t() - now);
                    temp_Date_start = Date;
                }
                if (abs(dt2.toTime_t() - now) <= min_sec_Date_finish) {
                    min_sec_Date_finish = abs(dt2.toTime_t() - now);
                    temp_Date_finish = Date;
                }
            }
            Date_start = temp_Date_start;
            ui->Starting_date->setDateTime(QDateTime::fromString(Date_start, fmt));
            Date_finish = temp_Date_finish;
            ui->End_date->setDateTime(QDateTime::fromString(Date_finish, fmt));
            }
        Name2 = Name; Series2 = Series; Sensor2 = Sensor; Date_start2 = Date_start; dt12 = dt1; Date_finish2 = Date_finish; dt22 = dt1; chart_type2 = chart_type; calculating_graphs2 = calculating_graphs;
        ui->Data_panel->appendPlainText("save graph_2 -> Name: " + Name2 + " -> " + Series2 + " date: from " + Date_start2 + " to " + Date_finish2);
        }
    if(arg1 == 0){ ui->Data_panel->appendPlainText("empty graph_2");
        }

}

void Practic::on_Graph_3_stateChanged(int arg1)
{
    if(arg1){
        if (checking_the_time(Date_start, Date_finish) == 0){
            QString temp_Date_start, temp_Date_finish;
            int min_sec_Date_start = INT_MAX, min_sec_Date_finish = INT_MAX;
            for(auto it = myObj.begin(); it != myObj.end(); it++) {
                double now = 0;
                QJsonValue value = myObj.value(QString(it.key()));
                QJsonObject item = value.toObject();
                QString Date = item.value(QString("Date")).toString();
                now = QDateTime::fromString(Date, fmt).toTime_t();
                if (abs(dt1.toTime_t() - now) <= min_sec_Date_start) {
                    min_sec_Date_start = abs(dt1.toTime_t() - now);
                    temp_Date_start = Date;
                }
                if (abs(dt2.toTime_t() - now) <= min_sec_Date_finish) {
                    min_sec_Date_finish = abs(dt2.toTime_t() - now);
                    temp_Date_finish = Date;
                }
            }
            Date_start = temp_Date_start;
            ui->Starting_date->setDateTime(QDateTime::fromString(Date_start, fmt));
            Date_finish = temp_Date_finish;
            ui->End_date->setDateTime(QDateTime::fromString(Date_finish, fmt));
            }
        Name3 = Name; Series3 = Series; Sensor3 = Sensor; Date_start3 = Date_start; dt13 = dt1; Date_finish3 = Date_finish; dt23 = dt1; chart_type3 = chart_type; calculating_graphs3 = calculating_graphs;
        ui->Data_panel->appendPlainText("save graph_3 -> Name: " + Name3 + " -> " + Series3 + " date: from " + Date_start3 + " to " + Date_finish3);
        }
    if(arg1 == 0){ ui->Data_panel->appendPlainText("empty graph_3");
        }
}
