// SPDX-FileCopyrightText: 2026 Michael Wipplinger (micaah42)
//
// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef POLLINGMONITOR_H
#define POLLINGMONITOR_H

#include "qperformance_global.h"

#include <QObject>
#include <QTimer>

#include "monitor.h"

class QPERFORMANCE_EXPORT PollingMonitor : public Monitor
{
    Q_OBJECT
    Q_PROPERTY(int interval READ interval WRITE setInterval NOTIFY intervalChanged FINAL)
public:
    explicit PollingMonitor(QObject *parent = nullptr, int interval = 100);

    void setInterval(int newInterval);
    int interval() const;

protected:
    virtual void onTimeout() = 0;

private:
    virtual void deactivate() override;
    virtual void activate() override;

private:
    QTimer _timer;
};

#endif // POLLINGMONITOR_H
