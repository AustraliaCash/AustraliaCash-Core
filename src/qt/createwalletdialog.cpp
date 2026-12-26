// Copyright (c) 2019-2021 The Bitcoin Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#if defined(HAVE_CONFIG_H)
#include <config/bitcoin-config.h>
#endif

#include <interfaces/node.h>
#include <qt/createwalletdialog.h>
#include <qt/forms/ui_createwalletdialog.h>

#include <qt/guiutil.h>

#include <QPushButton>
#include <QCheckBox>
#include <QLabel>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QVBoxLayout>

CreateWalletDialog::CreateWalletDialog(QWidget* parent) :
    QDialog(parent, GUIUtil::dialog_flags),
    ui(new Ui::CreateWalletDialog)
{
    ui->setupUi(this);

    auto* recovery_checkbox = new QCheckBox(tr("Restore from a BIP39 recovery phrase"), this);
    recovery_checkbox->setObjectName("mnemonic_recovery_checkbox");
    auto* recovery_phrase = new QPlainTextEdit(this);
    recovery_phrase->setObjectName("mnemonic_recovery_phrase");
    recovery_phrase->setPlaceholderText(tr("Enter your BIP39 recovery phrase (12–24 words)"));
    recovery_phrase->setMaximumHeight(75);
    recovery_phrase->setVisible(false);
    auto* mnemonic_passphrase_label = new QLabel(tr("BIP39 passphrase (optional)"), this);
    auto* mnemonic_passphrase = new QLineEdit(this);
    mnemonic_passphrase->setObjectName("mnemonic_passphrase");
    mnemonic_passphrase->setEchoMode(QLineEdit::Password);
    mnemonic_passphrase->setPlaceholderText(tr("Separate from wallet encryption"));
    mnemonic_passphrase->setVisible(true);
    mnemonic_passphrase_label->setVisible(true);
    ui->verticalLayout->insertWidget(5, recovery_checkbox);
    ui->verticalLayout->insertWidget(6, recovery_phrase);
    ui->verticalLayout->insertWidget(7, mnemonic_passphrase_label);
    ui->verticalLayout->insertWidget(8, mnemonic_passphrase);
    connect(recovery_checkbox, &QCheckBox::toggled, this, [this, recovery_phrase](bool checked) {
        recovery_phrase->setVisible(checked);
        ui->buttonBox->button(QDialogButtonBox::Ok)->setText(checked ? tr("Restore") : tr("Create"));
        ui->encrypt_wallet_checkbox->setEnabled(true);
        ui->disable_privkeys_checkbox->setEnabled(!checked);
        ui->blank_wallet_checkbox->setEnabled(!checked);
        ui->external_signer_checkbox->setEnabled(!checked && m_has_signers);
        if (checked) {
            ui->disable_privkeys_checkbox->setChecked(false);
            ui->blank_wallet_checkbox->setChecked(false);
            ui->external_signer_checkbox->setChecked(false);
        }
        adjustSize();
    });

    auto update_create_enabled = [this, recovery_checkbox, recovery_phrase] {
        const bool phrase_ok = !recovery_checkbox->isChecked() || !recovery_phrase->toPlainText().trimmed().isEmpty();
        ui->buttonBox->button(QDialogButtonBox::Ok)->setEnabled(!ui->wallet_name_line_edit->text().trimmed().isEmpty() && phrase_ok);
    };
    connect(ui->wallet_name_line_edit, &QLineEdit::textChanged, this, [update_create_enabled](const QString&) { update_create_enabled(); });
    connect(recovery_phrase, &QPlainTextEdit::textChanged, this, update_create_enabled);
    connect(recovery_checkbox, &QCheckBox::toggled, this, [update_create_enabled](bool) { update_create_enabled(); });


    ui->buttonBox->button(QDialogButtonBox::Ok)->setText(tr("Create"));
    ui->buttonBox->button(QDialogButtonBox::Ok)->setEnabled(false);
    ui->wallet_name_line_edit->setFocus(Qt::ActiveWindowFocusReason);

    connect(ui->wallet_name_line_edit, &QLineEdit::textEdited, [update_create_enabled](const QString&) { update_create_enabled(); });

    connect(ui->encrypt_wallet_checkbox, &QCheckBox::toggled, [this](bool checked) {
        // Disable the disable_privkeys_checkbox and external_signer_checkbox when isEncryptWalletChecked is
        // set to true, enable it when isEncryptWalletChecked is false.
        ui->disable_privkeys_checkbox->setEnabled(!checked);
#ifdef ENABLE_EXTERNAL_SIGNER
        ui->external_signer_checkbox->setEnabled(m_has_signers && !checked);
#endif
        // When the disable_privkeys_checkbox is disabled, uncheck it.
        if (!ui->disable_privkeys_checkbox->isEnabled()) {
            ui->disable_privkeys_checkbox->setChecked(false);
        }

        // When the external_signer_checkbox box is disabled, uncheck it.
        if (!ui->external_signer_checkbox->isEnabled()) {
            ui->external_signer_checkbox->setChecked(false);
        }

    });

    connect(ui->external_signer_checkbox, &QCheckBox::toggled, [this](bool checked) {
        ui->encrypt_wallet_checkbox->setEnabled(!checked);
        ui->blank_wallet_checkbox->setEnabled(!checked);
        ui->disable_privkeys_checkbox->setEnabled(!checked);

        // The external signer checkbox is only enabled when a device is detected.
        // In that case it is checked by default. Toggling it restores the other
        // options to their default.
        ui->encrypt_wallet_checkbox->setChecked(false);
        ui->disable_privkeys_checkbox->setChecked(checked);
        ui->blank_wallet_checkbox->setChecked(false);
    });

    connect(ui->disable_privkeys_checkbox, &QCheckBox::toggled, [this](bool checked) {
        // Disable the encrypt_wallet_checkbox when isDisablePrivateKeysChecked is
        // set to true, enable it when isDisablePrivateKeysChecked is false.
        ui->encrypt_wallet_checkbox->setEnabled(!checked);

        // Wallets without private keys cannot set blank
        ui->blank_wallet_checkbox->setEnabled(!checked);
        if (checked) {
            ui->blank_wallet_checkbox->setChecked(false);
        }

        // When the encrypt_wallet_checkbox is disabled, uncheck it.
        if (!ui->encrypt_wallet_checkbox->isEnabled()) {
            ui->encrypt_wallet_checkbox->setChecked(false);
        }
    });

    connect(ui->blank_wallet_checkbox, &QCheckBox::toggled, [this](bool checked) {
        // Disable the disable_privkeys_checkbox when blank_wallet_checkbox is checked
        // as blank-ness only pertains to wallets with private keys.
        ui->disable_privkeys_checkbox->setEnabled(!checked);
        if (checked) {
            ui->disable_privkeys_checkbox->setChecked(false);
        }
    });

#ifndef ENABLE_EXTERNAL_SIGNER
        //: "External signing" means using devices such as hardware wallets.
        ui->external_signer_checkbox->setToolTip(tr("Compiled without external signing support (required for external signing)"));
        ui->external_signer_checkbox->setEnabled(false);
        ui->external_signer_checkbox->setChecked(false);
#endif

}

CreateWalletDialog::~CreateWalletDialog()
{
    delete ui;
}

void CreateWalletDialog::setSigners(const std::vector<std::unique_ptr<interfaces::ExternalSigner>>& signers)
{
    m_has_signers = !signers.empty();
    if (m_has_signers) {
        ui->external_signer_checkbox->setEnabled(true);
        ui->external_signer_checkbox->setChecked(true);
        ui->encrypt_wallet_checkbox->setEnabled(false);
        ui->encrypt_wallet_checkbox->setChecked(false);
        // The order matters, because connect() is called when toggling a checkbox:
        ui->blank_wallet_checkbox->setEnabled(false);
        ui->blank_wallet_checkbox->setChecked(false);
        ui->disable_privkeys_checkbox->setEnabled(false);
        ui->disable_privkeys_checkbox->setChecked(true);
        const std::string label = signers[0]->getName();
        ui->wallet_name_line_edit->setText(QString::fromStdString(label));
        ui->buttonBox->button(QDialogButtonBox::Ok)->setEnabled(true);
    } else {
        ui->external_signer_checkbox->setEnabled(false);
    }
}

QString CreateWalletDialog::walletName() const
{
    return ui->wallet_name_line_edit->text();
}

bool CreateWalletDialog::isEncryptWalletChecked() const
{
    return ui->encrypt_wallet_checkbox->isChecked();
}

bool CreateWalletDialog::isDisablePrivateKeysChecked() const
{
    return ui->disable_privkeys_checkbox->isChecked();
}

bool CreateWalletDialog::isMakeBlankWalletChecked() const
{
    return ui->blank_wallet_checkbox->isChecked();
}

bool CreateWalletDialog::isExternalSignerChecked() const
{
    return ui->external_signer_checkbox->isChecked();
}

bool CreateWalletDialog::isMnemonicRecovery() const
{
    return findChild<QCheckBox*>("mnemonic_recovery_checkbox")->isChecked();
}

QString CreateWalletDialog::mnemonic() const
{
    return findChild<QPlainTextEdit*>("mnemonic_recovery_phrase")->toPlainText().trimmed();
}

QString CreateWalletDialog::mnemonicPassphrase() const
{
    return findChild<QLineEdit*>("mnemonic_passphrase")->text();
}
