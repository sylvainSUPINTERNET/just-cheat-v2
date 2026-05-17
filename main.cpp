#include <iostream>
#include <thread>
#include <chrono>
#include <functional>

#include <windows.h>
#include <QApplication>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QLineEdit>
#include <QPushButton>
#include <QNetworkAccessManager>
#include <QNetworkReply>

#include <Utils.h>

int main(int argc, char* argv[])
{

    QApplication app(argc, argv);
    
    QNetworkAccessManager* networkManager = new QNetworkAccessManager();


    QWidget window;
    window.setWindowTitle("JustCheat");
    //window.resize(600, 400);
    window.showMaximized();

    auto* layout  = new QVBoxLayout(&window);
    auto* history = new QTextEdit();
    auto* input   = new QTextEdit();
    auto* btn     = new QPushButton("Envoyer");

    history->setReadOnly(true);

    input->setMaximumHeight(60);

    auto* row = new QHBoxLayout();
    row->addWidget(input);
    row->addWidget(btn);

    layout->addWidget(history);
    layout->addLayout(row);

    HWND hwnd = (HWND)window.winId();
    SetWindowDisplayAffinity(hwnd, WDA_EXCLUDEFROMCAPTURE);

    QObject::connect(btn, &QPushButton::clicked, [&]() {
        // QString text = input->toPlainText().trimmed();
        // if (text.isEmpty()) return;
        // history->append("Vous : " + text);
        // input->clear();

        QNetworkRequest request(QUrl("https://jsonplaceholder.typicode.com/todos/2"));
        QNetworkReply* x = networkManager->get(request);
        QObject::connect(x, &QNetworkReply::readyRead, [=]() {
            QByteArray data = x->readAll();
            qDebug() << data;
            history->append(data);
        });

        QObject::connect(x, &QNetworkReply::finished, [=]() {
            x->deleteLater();
        });
    });

    window.show();

    // QNetworkRequest request(QUrl("https://api.anthropic.com/v1/messages"));
    // request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    // request.setRawHeader("x-api-key", "sk-...");
    // request.setRawHeader("anthropic-version", "2023-06-01");
    // request.setRawHeader("Accept", "text/event-stream"); // SSE

    // QByteArray body = R"({
    //     "model": "claude-opus-4-20250514",
    //     "max_tokens": 1024,
    //     "stream": true,
    //     "messages": [{"role": "user", "content": "Bonjour"}]
    // })"; 

    //QNetworkReply* reply = networkManager->post(request, body);

    QNetworkRequest request(QUrl("https://jsonplaceholder.typicode.com/todos/1"));
    QNetworkReply* reply = networkManager->get(request);


    QObject::connect(reply, &QNetworkReply::readyRead, [=]() {
        QByteArray m_buffer = reply->readAll();
        history->setText(m_buffer);
    });

    QObject::connect(reply, &QNetworkReply::finished, [=]() {
        reply->deleteLater();
    });

    return app.exec();
}
