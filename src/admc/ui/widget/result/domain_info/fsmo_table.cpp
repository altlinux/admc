/*
 * ADMC - AD Management Center
 *
 * Copyright (C) 2025-2026 BaseALT Ltd.
 * Copyright (C) 2025 Semyon Knyazev
 * Copyright (C) 2026 Artyom V. Poptsov
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */

#include <QMessageBox>
#include <QPushButton>

#include "adldap.h"
#include "core/ad.h"
#include "core/fsmo.h"
#include "core/globals.h"
#include "core/managers/icon_manager.h"
#include "ui/status.h"
#include "ui/utils.h"
#include "ui/widget/fsmo/fsmo_utils.h"
#include "ui/widget/result/domain_info/fsmo_table.h"
#include "ui/widget/result/domain_info/ui_fsmo_table.h"

FsmoTableWidget::FsmoTableWidget(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::FsmoTableWidget) {
    ui->setupUi(this);

    ui->fsmo_group_box->setAlignment(Qt::AlignLeft);
    ui->fsmo_table->setColumnCount(FsmoColumn_COUNT);
    ui->fsmo_table->setRowCount(int(FSMORole_COUNT));
    ui->fsmo_table->setHorizontalHeaderLabels(
        {tr("FSMO role"), tr("Host"), tr("Role capture")});
    ui->fsmo_table->setSortingEnabled(false);
    for (int role = 0; role < FSMORole_COUNT; ++role) {
        QTableWidgetItem *fsmo_item =
            new QTableWidgetItem(
                g_icon_manager->category_icon(ADMC_CATEGORY_FSMO_ROLE),
                fsmo_role_to_string(FSMORole(role)));
        ui->fsmo_table->setItem(role, (int)FsmoColumn_Role, fsmo_item);
        fsmo_item->setFlags(fsmo_item->flags() & ~Qt::ItemIsEditable);
        fsmo_item->setData(ItemRole_FsmoRole, role);
    }

    ui->fsmo_table->resizeColumnToContents(0);
    ui->fsmo_table->horizontalHeader()->setSectionResizeMode(
        0, QHeaderView::Interactive);
    for (int i = 1; i < ui->fsmo_table->columnCount(); ++i) {
        ui->fsmo_table->horizontalHeader()->setSectionResizeMode(
            i, QHeaderView::Stretch);
    }

    ui->fsmo_table->verticalHeader()->setSectionResizeMode(
        QHeaderView::Stretch);
    ui->fsmo_table->verticalHeader()->setHidden(true);


    connect(ui->fsmo_table, &QTableWidget::itemChanged,
            this, &FsmoTableWidget::on_fsmo_capture);
}

FsmoTableWidget::~FsmoTableWidget() {
    delete ui;
}

void FsmoTableWidget::update(AdInterface &ad,
                             const QList<AdObject> &hosts_list) {
    for (const AdObject &host_obj : hosts_list) {
        dn_dns_name_map[host_obj.get_dn()] =
            host_obj.get_string(ATTRIBUTE_DNS_HOST_NAME);
    }

    current_dc_dns_name = ad_current_dc_dns_host_name(ad);
    for (int row = 0; row < FSMORole_COUNT; ++row) {
        const QString current_master =
            fsmo_current_master_for_role(ad, FSMORole(row));
        QTableWidgetItem *host_item =
            new QTableWidgetItem(g_icon_manager->item_icon(ItemIcon_Domain),
                                 current_master);
        ui->fsmo_table->setItem(row, (int)FsmoColumn_Host, host_item);
        host_item->setFlags(host_item->flags() & ~Qt::ItemIsEditable);

        QPushButton *capture_button = new QPushButton(tr("Capture"));
        ui->fsmo_table->setCellWidget(row, FsmoColumn_Capture, capture_button);
        capture_button->setProperty(button_property_row, row);
        connect(capture_button, &QPushButton::clicked,
                this, &FsmoTableWidget::on_fsmo_capture);

        if (current_dc_dns_name == current_master) {
            capture_button->setText(tr("Captured"));
            capture_button->setDisabled(true);
        }
    }
}

void FsmoTableWidget::update_role_owner(const QString &new_master_dn,
                                        const QString &fsmo_role_dn) {
    const QString new_master_dns_name =
        dn_dns_name_map.value(new_master_dn, QString());
    if (new_master_dns_name.isEmpty()) {
        return;
    }

    FSMORole role;
    if (fsmo_role_from_dn(fsmo_role_dn, role)) {
        const uint32_t row_count = ui->fsmo_table->rowCount();
        for (uint32_t row = 0; row < row_count; ++row) {
            QTableWidgetItem* role_item =
                ui->fsmo_table->item(row, FsmoColumn_Role);
            if (! role_item) {
                continue;
            }
            FSMORole item_role =
                (FSMORole) role_item->data(Qt::UserRole).toInt();
            if (item_role == role) {
                ui->fsmo_table->item(row, FsmoColumn_Host)->setText(
                    new_master_dns_name);
                if (new_master_dns_name == current_dc_dns_name) {
                    QPushButton *btn =
                        qobject_cast<QPushButton*>(
                            ui->fsmo_table->cellWidget(row, FsmoColumn_Capture));
                    if (btn) {
                        btn->setText(tr("Captured"));
                        btn->setDisabled(true);
                    }
                }
            }
        }
    }
}

QMessageBox::StandardButton FsmoTableWidget::fsmo_capture_question(
    const QString &role)
{
    return QMessageBox::question(this,
                                 tr("FSMO capture"),
                                 tr("Take over the role ") + role + "?");
}

void FsmoTableWidget::on_fsmo_capture() {
    QPushButton* btn = qobject_cast<QPushButton*>(sender());
    if (!btn) {
        return;
    }

    AdInterface ad;
    if (ad_failed(ad, this)) {
        return;
    }

    int row = btn->property(button_property_row).toInt();
    const QString role_str = ui->fsmo_table->item(row, FsmoColumn_Role)->text();
    QMessageBox::StandardButton ans = fsmo_capture_question(role_str);
    if (ans == QMessageBox::Yes) {
        FSMORole role =
            (FSMORole)ui->fsmo_table->item(
                row, FsmoColumn_Role)->data(ItemRole_FsmoRole).toInt();
        const QString role_dn = fsmo_dn_from_role(role);
        const AdObject rootDSE = ad.search_object("");
        const QString new_master_service =
            rootDSE.get_string(ATTRIBUTE_DS_SERVICE_NAME);

        const bool success = ad.attribute_replace_string(
            role_dn,
            ATTRIBUTE_FSMO_ROLE_OWNER,
            new_master_service);
        if (success) {
            btn->setText(tr("Captured"));
            btn->setDisabled(true);
            ui->fsmo_table->item(row, FsmoColumn_Host)->setText(
                current_dc_dns_name);
            g_status->display_ad_messages(ad, this);
        }
        else {
            g_status->add_message(tr("Failed to capture role") + role_str,
                                  StatusType_Error);
            btn->setEnabled(true);
            btn->setText(tr("Capture"));
        }
    }
}

void FsmoTableWidget::retranslate_ui() {
    ui->fsmo_table->setHorizontalHeaderLabels(
        {tr("FSMO role"), tr("Host"), tr("Role capture")});
    ui->retranslateUi(this);
}

bool FsmoTableWidget::event(QEvent *event) {
    if (event->type() == QEvent::LanguageChange) {
        retranslate_ui();
    }
    return QObject::event(event);
}
