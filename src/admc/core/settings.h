/*
 * ADMC - AD Management Center
 *
 * Copyright (C) 2020-2026 BaseALT Ltd.
 * Copyright (C) 2020 Igor Chudov
 * Copyright (C) 2020-2022 Dmitry Degtyarev
 * Copyright (C) 2023-2026 Semyon Knyazev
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

/**
 * @file settings.h
 * @brief Utility functions for saving and loading settings using QSettings.
 */

#ifndef SETTINGS_H
#define SETTINGS_H

#include <QVariant>

class QAction;
class QVariant;
class QWidget;
class QHeaderView;
class QDialog;
class QObject;

/**
 * A macro to define setting names to guarantee that all setting names are
 * unique.  For example, when called with SETTING as an argument, the macro
 * produces the following code:
 *
 * @code{cpp}
 * const QString SETTING = "SETTING";
 * @endcode
 */
#define DEFINE_SETTING(SETTING) \
    const QString SETTING = #SETTING;

// Widget state
DEFINE_SETTING(SETTING_main_window_state);
DEFINE_SETTING(SETTING_attributes_tab_filter_state);
DEFINE_SETTING(SETTING_console_widget_state);
DEFINE_SETTING(SETTING_policy_results_state);
DEFINE_SETTING(SETTING_policy_ou_results_state);
DEFINE_SETTING(SETTING_inheritance_widget_state);
DEFINE_SETTING(SETTING_find_results_state);
DEFINE_SETTING(SETTING_console_filter_dialog_state);
DEFINE_SETTING(SETTING_select_object_advanced_dialog_console_state);
DEFINE_SETTING(SETTING_find_object_dialog_console_state);
DEFINE_SETTING(SETTING_find_policy_dialog_console_state);

// Widget geometry
DEFINE_SETTING(SETTING_main_window_geometry);
DEFINE_SETTING(SETTING_properties_dialog_geometry);
DEFINE_SETTING(SETTING_console_filter_dialog_geometry);
DEFINE_SETTING(SETTING_find_object_dialog_geometry);
DEFINE_SETTING(SETTING_select_object_dialog_geometry);
DEFINE_SETTING(SETTING_select_container_dialog_geometry);
DEFINE_SETTING(SETTING_object_multi_dialog_geometry);
DEFINE_SETTING(SETTING_connection_options_dialog_geometry);
DEFINE_SETTING(SETTING_changelog_dialog_geometry);
DEFINE_SETTING(SETTING_error_log_dialog_geometry);
DEFINE_SETTING(SETTING_select_well_known_trustee_dialog_geometry);
DEFINE_SETTING(SETTING_select_object_match_dialog_geometry);
DEFINE_SETTING(SETTING_edit_query_item_dialog_geometry);
DEFINE_SETTING(SETTING_create_user_dialog_geometry);
DEFINE_SETTING(SETTING_create_group_dialog_geometry);
DEFINE_SETTING(SETTING_create_computer_dialog_geometry);
DEFINE_SETTING(SETTING_create_ou_dialog_geometry);
DEFINE_SETTING(SETTING_rename_user_dialog_geometry);
DEFINE_SETTING(SETTING_rename_group_dialog_geometry);
DEFINE_SETTING(SETTING_rename_other_dialog_geometry);
DEFINE_SETTING(SETTING_rename_policy_dialog_geometry);
DEFINE_SETTING(SETTING_create_query_folder_dialog_geometry);
DEFINE_SETTING(SETTING_create_query_item_dialog_geometry);
DEFINE_SETTING(SETTING_edit_query_folder_dialog_geometry);
DEFINE_SETTING(SETTING_password_dialog_geometry);
DEFINE_SETTING(SETTING_create_policy_dialog_geometry);
DEFINE_SETTING(SETTING_select_object_advanced_dialog_geometry);
DEFINE_SETTING(SETTING_select_policy_dialog_geometry);
DEFINE_SETTING(SETTING_filter_dialog_geometry);
DEFINE_SETTING(SETTING_class_filter_dialog_geometry);
DEFINE_SETTING(SETTING_schedule_hours_dialog_geometry);
DEFINE_SETTING(SETTING_logon_computers_dialog_geometry);
DEFINE_SETTING(SETTING_bool_attribute_dialog_geometry);
DEFINE_SETTING(SETTING_datetime_attribute_dialog_geometry);
DEFINE_SETTING(SETTING_list_attribute_dialog_geometry);
DEFINE_SETTING(SETTING_octet_attribute_dialog_geometry);
DEFINE_SETTING(SETTING_string_attribute_dialog_geometry);
DEFINE_SETTING(SETTING_number_attribute_dialog_geometry);
DEFINE_SETTING(SETTING_hex_number_attribute_dialog_geometry);
DEFINE_SETTING(SETTING_fsmo_dialog_geometry);
DEFINE_SETTING(SETTING_create_shared_folder_dialog_geometry);
DEFINE_SETTING(SETTING_create_contact_dialog_geometry);
DEFINE_SETTING(SETTING_find_policy_dialog_geometry);
DEFINE_SETTING(SETTING_time_span_attribute_dialog_geometry);

// Header state
DEFINE_SETTING(SETTING_results_header);
DEFINE_SETTING(SETTING_find_results_header);
DEFINE_SETTING(SETTING_attributes_tab_header_state);
DEFINE_SETTING(SETTING_select_object_header_state);
DEFINE_SETTING(SETTING_membership_tab_header_state);
DEFINE_SETTING(SETTING_organization_tab_header_state);
DEFINE_SETTING(SETTING_common_permissions_header_state);
DEFINE_SETTING(SETTING_extended_permissions_header_state);
DEFINE_SETTING(SETTING_delegation_permissions_header_state);
DEFINE_SETTING(SETTING_creation_deletion_permissions_header_state);
DEFINE_SETTING(SETTING_read_write_permissions_header_state);
DEFINE_SETTING(SETTING_select_object_match_header_state);

// Bool
DEFINE_SETTING(SETTING_advanced_features);
DEFINE_SETTING(SETTING_confirm_actions);
DEFINE_SETTING(SETTING_show_non_containers_in_console_tree);
DEFINE_SETTING(SETTING_last_name_before_first_name);
DEFINE_SETTING(SETTING_log_searches);
DEFINE_SETTING(SETTING_timestamp_log);
DEFINE_SETTING(SETTING_sasl_nocanon);
DEFINE_SETTING(SETTING_show_login);
DEFINE_SETTING(SETTING_show_password);
DEFINE_SETTING(SETTING_domain_is_default);
DEFINE_SETTING(SETTING_load_optional_attribute_values);
DEFINE_SETTING(SETTING_show_middle_name_when_creating);
DEFINE_SETTING(SETTING_use_system_credentials)
DEFINE_SETTING(SETTING_show_login_window_on_startup)

// Other
DEFINE_SETTING(SETTING_host);
DEFINE_SETTING(SETTING_locale);
DEFINE_SETTING(SETTING_query_folders);
DEFINE_SETTING(SETTING_query_items);
DEFINE_SETTING(SETTING_port);
DEFINE_SETTING(SETTING_cert_strategy);
DEFINE_SETTING(SETTING_last_opened_version);
DEFINE_SETTING(SETTING_object_filter);
DEFINE_SETTING(SETTING_object_filter_enabled);
DEFINE_SETTING(SETTING_object_display_limit);
DEFINE_SETTING(SETTING_custom_domain);
DEFINE_SETTING(SETTING_current_icon_theme);
DEFINE_SETTING(SETTING_last_logged_user)
DEFINE_SETTING(SETTING_remembered_principals)
DEFINE_SETTING(SETTING_was_last_exit_logout)

// Feature flags
//
// NOTE: this set of settings is not editable anywhere
// within the app. Instead it should be manually edited
// by hand in ADMC.conf. If you want to forcefully
// enable it for a new version, set it manually in
// main.cpp so that it overwrites default value as well
// as any values defined in .conf file.
DEFINE_SETTING(SETTING_feature_profile_tab);
DEFINE_SETTING(SETTING_feature_dev_mode);
DEFINE_SETTING(SETTING_feature_current_locale_first);

const QList<QString> SIMPLE_SETTINGS_LIST = {
    SETTING_confirm_actions,
    SETTING_last_name_before_first_name,
    SETTING_log_searches,
    SETTING_timestamp_log,
    SETTING_show_login,
    SETTING_load_optional_attribute_values,
    SETTING_show_middle_name_when_creating,
    SETTING_show_login_window_on_startup
};

QVariant settings_get_variant(const QString setting);
void settings_set_variant(const QString setting, const QVariant &value);
void settings_save_main_window_geometry(const QByteArray &geometry);
void settings_save_main_window_state(const QByteArray &state);
QByteArray settings_load_main_window_state();
void settings_save_console_state(const QVariant &state);
QVariant settings_load_console_state();
QString settings_load_last_opened_version();
void settings_save_last_opened_version();
bool settings_has_admc_been_updated();
void settings_setup_dialog_geometry(const QString setting, QDialog *dialog);
bool settings_restore_geometry(const QString setting, QWidget *widget);
bool settings_restore_main_window_geometry(QWidget* widget);
void settings_save_header_state(const QString setting, QHeaderView *header);
bool settings_restore_header_state(const QString setting, QHeaderView *header);
bool settings_are_creds_saved(const QString &username);
QStringList settings_get_remembered_principals();
const QLocale settings_get_current_locale();
const QString settings_get_current_icon_theme();
bool settings_get_bool(const QString &setting);
QString settings_get_string(const QString &setting);
int settings_get_int(const QString &setting);
QByteArray settings_get_byte_array(const QString &setting);
QHash<QString, QVariant> settings_get_hash(const QString &setting);
bool settings_show_login_window_on_startup();
bool settings_was_last_exit_logout();
QString settings_get_last_logged_user();

#endif /* SETTINGS_H */
