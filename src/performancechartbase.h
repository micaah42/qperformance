// SPDX-FileCopyrightText: 2026 Michael Wipplinger (micaah42)
//
// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef PERFORMANCECHARTBASE_H
#define PERFORMANCECHARTBASE_H

#include "qperformance_global.h"

#include <QElapsedTimer>
#include <QQuickPaintedItem>
#include <QTimer>

#include "monitor.h"

class QPERFORMANCE_EXPORT PerformanceChartBase : public QQuickPaintedItem
{
    Q_OBJECT
    QML_ELEMENT
    QML_UNCREATABLE("PerformanceChartBase is Abstract")

    /**
     * @brief Duration (in seconds) of the time window displayed on the chart.
     */
    Q_PROPERTY(double duration READ duration WRITE setDuration NOTIFY durationChanged FINAL)

    /**
     * @brief List of colors used to render multiple data series.
     */
    Q_PROPERTY(QList<QColor> colors READ colors WRITE setColors NOTIFY colorsChanged FINAL)

    /**
     * @brief List of line widths used to render multiple data series.
     */
    Q_PROPERTY(QList<double> lineWidths READ lineWidths WRITE setLineWidths NOTIFY lineWidthsChanged FINAL)

    /**
    * @brief Redraws happen at most every maxUpdateInterval milliseconds or when new data is ready.
     */
    Q_PROPERTY(int maxUpdateInterval READ maxUpdateInterval WRITE setMaxUpdateInterval NOTIFY maxUpdateIntervalChanged FINAL)

    /**
     * @brief Limits for the plotted minimum on the y-axis.
     */
    Q_PROPERTY(double min READ min WRITE setMin NOTIFY minChanged FINAL)

    /**
     * @brief Limits for the plotted maximum on the y-axis.
     */
    Q_PROPERTY(double max READ max WRITE setMax NOTIFY maxChanged FINAL)

    /**
     * @brief Minimum value currently in the plot.
     */
    Q_PROPERTY(double minValue READ minValue WRITE setMinValue NOTIFY minValueChanged FINAL)
    
    /**
     * @brief Maximum value currently in the plot.
     */
    Q_PROPERTY(double maxValue READ maxValue WRITE setMaxValue NOTIFY maxValueChanged FINAL)

    /**
     * @brief Monitor to obtain data from.
     */
    Q_PROPERTY(Monitor *monitor READ monitor WRITE setMonitor NOTIFY monitorChanged FINAL)

public:
    PerformanceChartBase();
    ~PerformanceChartBase();

    double duration() const;
    void setDuration(double newDuration);

    const QList<QColor> &colors() const;
    void setColors(const QList<QColor> &newColors);

    int maxUpdateInterval() const;
    void setMaxUpdateInterval(int newMaxUpdateInterval);

    double min() const;
    void setMin(double newMin);

    double max() const;
    void setMax(double newMax);

    QList<double> thickness() const;
    void setThickness(const QList<double> &newThickness);

    QList<double> lineWidths() const;
    void setLineWidths(const QList<double> &newLineWidths);

    Monitor *monitor() const;
    void setMonitor(Monitor *newMonitor);

    double maxValue() const;
    void setMaxValue(double newMaxValue);

    double minValue() const;
    void setMinValue(double newMinValue);

public slots:
    /**
     * @brief Adds new data values to the chart at the given timestamp.
     *
     * @param values A list of new values to append. Each entry corresponds to a different series.
     * @param t The timestamp associated with the new data (in milliseconds since epoch or arbitrary reference).
     */
    virtual void pushValues2(const QList<double> &values, qint64 t) = 0;
    void pushValues(const QList<double> &values);
    void requestUpdate();

    /**
     * @brief Clears all existing data and resets the chart to an empty state.
     */
    virtual void reset() = 0;

signals:
    void durationChanged();
    void colorsChanged();
    void maxUpdateIntervalChanged();
    void lineWidthsChanged();
    void minChanged();
    void maxChanged();
    void monitorChanged();
    void maxValueChanged();
    void minValueChanged();

protected:
    qint64 elapsedTime() const;
    double lineWidth(int i) const;
    QColor color(int i) const;

private:
    double _min;
    double _max;

    double _duration;
    QList<QColor> _colors;
    QList<double> _lineWidths;

    QTimer _updateTimer;
    QElapsedTimer _elapsedTimer;
    QPointer<Monitor> _monitor;
    double _maxValue;
    double _minValue;
};

#endif // PERFORMANCECHARTBASE_H
