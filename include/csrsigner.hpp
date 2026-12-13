// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <memory>
#include <unordered_map>

#include <QFile>
#include <QObject>

#include <botan/x509_ca.h>
#include <botan/x509cert.h>
#include <botan/pkcs10.h>
#include <botan/pkcs8.h>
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

        inline const static std::unordered_map<Botan::OID, std::string> oidToHashAlgoMap = {
            {Botan::OID({1, 2, 840, 113549, 1, 1, 11}), "SHA-256"}, // SHA256withRSA
            {Botan::OID({1, 2, 840, 113549, 1, 1, 12}), "SHA-384"}, // SHA384withRSA
            {Botan::OID({1, 2, 840, 113549, 1, 1, 13}), "SHA-512"}, // SHA512withRSA

            {Botan::OID({1, 2, 840, 10045, 4, 3, 2}), "SHA-256"}, // ECDSA-with-SHA256
            {Botan::OID({1, 2, 840, 10045, 4, 3, 3}), "SHA-384"}, // ECDSA-with-SHA384
            {Botan::OID({1, 2, 840, 10045, 4, 3, 4}), "SHA-512"}, // ECDSA-with-SHA512

            {Botan::OID({1, 3, 101, 112}), "Pure"}, // Ed25519
            {Botan::OID({1, 3, 101, 113}), "Pure"}, // Ed448
        };
    };
} // namespace SignCert
