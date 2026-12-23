/*
    SPDX-FileCopyrightText: 2018 Nicolas Fella <nicolas.fella@gmx.de>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#ifndef BRIGHTNESSMANAGER_H
#define BRIGHTNESSMANAGER_H

#include <QObject>
#include <qqmlregistration.h>

class BrightnessBackend : public QObject
{
public:
    explicit BrightnessBackend(QObject *parent = nullptr)
        : QObject(parent)
    {
    }
    ~BrightnessBackend() override = default;

public:
    virtual void toggleBrightness();

protected:
    virtual void setBrightness(float brightness) = 0;
    virtual float brightness() const = 0;
    virtual float maxBrightness() const = 0;

private:
    bool m_maximized = false;
    float m_previousValue = {};
};

class BrightnessManager : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit BrightnessManager(QObject *parent = nullptr);
    ~BrightnessManager() override;

public Q_SLOTS:
    void toggleBrightness();

private:
    BrightnessBackend *m_backend = nullptr;
};

#endif //  BRIGHTNESSMANAGER_H
