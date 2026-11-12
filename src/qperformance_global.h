// SPDX-FileCopyrightText: 2026 Michael Wipplinger (micaah42)
//
// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef QPERFORMANCE_GLOBAL_H
#define QPERFORMANCE_GLOBAL_H

#include <QtCore/qglobal.h>
#if defined(QPERFORMANCE_STATIC)
#define QPERFORMANCE_EXPORT
#elif defined(QPERFORMANCE_LIBRARY)
#define QPERFORMANCE_EXPORT Q_DECL_EXPORT
#else
#define QPERFORMANCE_EXPORT Q_DECL_IMPORT
#endif
#endif // QPERFORMANCE_GLOBAL_H
