// Copyright 2025 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#include "chrome/browser/ui/browser_window/public/embedder_browser_window_features.h"

#include "base/feature_list.h"
#include "chrome/browser/browser_process.h"
#include "chrome/browser/cloud_chrome/cloud_browsing.h"
#include "chrome/browser/cloud_chrome/command_bar/command_bar_features.h"
#include "chrome/browser/cloud_chrome/command_bar/command_bar_service.h"
#include "chrome/browser/cloud_chrome/command_bar/space_command_bar_environment.h"
#include "chrome/browser/global_features.h"
#include "chrome/browser/ui/browser_window/public/browser_window_interface.h"
#include "chrome/browser/ui/views/cloud_chrome/command_bar_host.h"
#include "chrome/browser/ui/views/frame/browser_view.h"

DEFINE_USER_DATA(EmbedderBrowserWindowFeatures);

EmbedderBrowserWindowFeatures::EmbedderBrowserWindowFeatures(
    BrowserWindowInterface* browser)
    : scoped_data_holder_(browser->GetUnownedUserDataHost(), *this) {}

EmbedderBrowserWindowFeatures::~EmbedderBrowserWindowFeatures() = default;

// static
EmbedderBrowserWindowFeatures* EmbedderBrowserWindowFeatures::From(
    BrowserWindowInterface* browser) {
  return Get(browser->GetUnownedUserDataHost());
}

void EmbedderBrowserWindowFeatures::Init(BrowserWindowInterface* browser) {
  // Check the flag before touching the browser process so a disabled build is
  // inert even where no browser process exists (unit tests).
  if (!base::FeatureList::IsEnabled(
          cloud_chrome::command_bar::kCloudChromeCommandBar) ||
      !cloud_chrome::IsSpacesEnabled(browser->GetProfile())) {
    return;
  }
  browser_ = browser;
  // Null unless this is a normal, non-off-the-record window with a Space
  // service. The views host is attached later, once it exists.
  command_bar_service_ = cloud_chrome::command_bar::MaybeCreateCommandBarService(
      g_browser_process->GetFeatures()->space_browser_service(), browser);
}

void EmbedderBrowserWindowFeatures::InitPostWindowConstruction(
    BrowserWindowInterface* browser) {
  // Embedder implementation goes here.
}

void EmbedderBrowserWindowFeatures::InitPostBrowserViewConstruction(
    BrowserView* browser_view) {
  if (!command_bar_service_ || !browser_) {
    return;
  }
  // The only views object of the command bar. Without it the service cannot
  // show, and Cmd+T keeps creating a stock tab.
  command_bar_host_ = std::make_unique<cloud_chrome::views_ui::CommandBarHost>(
      browser_, command_bar_service_.get());
  command_bar_service_->SetHost(command_bar_host_.get());
}

void EmbedderBrowserWindowFeatures::TearDownPreBrowserWindowDestruction() {
  if (command_bar_service_) {
    // Close any open bar while the window and its host are still alive.
    command_bar_service_->Hide();
    command_bar_service_->SetHost(nullptr);
  }
  // The host before the service: it holds a pointer to the service.
  command_bar_host_.reset();
  command_bar_service_.reset();
  browser_ = nullptr;
}
