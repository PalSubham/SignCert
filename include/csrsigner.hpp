// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <QFile>
#include <QObject>

#include <botan/x509_ca.h>
#include <botan/x509cert.h>
#include <botan/pkcs10.h>
#include <botan/rng.h>

#include "types.hpp"

namespace SignCert
{
    class CSRSigner : public QObject
    {
        Q_OBJECT

    public:
        explicit CSRSigner(QObject *parent = nullptr);

        void sign(
            const QString &csrFile,
            const QString &caFile,
            const QString &caKeyFile,
            const qint64 days,
            const QString &outDir,
            const QString &outFileName,
            const Types::OutputFormat &outFileType
        );

    signals:
        void info(const QString &info);
        void warn(const QString &warn);
        void error(const QString &error);
        void debug(const QString &debug);
        void passwordProvided(const QString &password);
        void needPassword();
        void cancelPassword();
        void finished();

    private:
        std::unique_ptr<Botan::RandomNumberGenerator> rng;
        bool m_passwordCancelled = false;

        std::unique_ptr<Botan::PKCS10_Request> load_csr(const QString &csrFile);
        std::unique_ptr<Botan::X509_Certificate> load_ca(const QString &caFile);
        std::unique_ptr<Botan::Private_Key> load_ca_key(const QString &caKeyFile);

        std::unique_ptr<Botan::X509_CA> make_ca(const Botan::X509_Certificate &ca, const Botan::Private_Key &ca_key);
        const std::string fetch_password();

        static void file_close(QFile *f);
    };
} // namespace SignCert
