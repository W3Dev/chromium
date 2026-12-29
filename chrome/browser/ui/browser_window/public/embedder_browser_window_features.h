// Copyright 2025 The Chromium Authors
// Use of this source code is governed by a BSD-style license that can be
// found in the LICENSE file.

#ifndef CHROME_BROWSER_UI_BROWSER_WINDOW_PUBLIC_EMBEDDER_BROWSER_WINDOW_FEATURES_H_
#define CHROME_BROWSER_UI_BROWSER_WINDOW_PUBLIC_EMBEDDER_BROWSER_WINDOW_FEATURES_H_

#include <memory>

#include "base/memory/raw_ptr.h"
#include "ui/base/unowned_user_data/scoped_unowned_user_data.h"

class BrowserView;
class BrowserWindowInterface;

namespace cloud_chrome::command_bar {
class CommandBarService;
}  // namespace cloud_chrome::command_bar

namespace cloud_chrome::views_ui {
class CommandBarHost;
}  // namespace cloud_chrome::views_ui

// This class should only be used by Chromium embedders, where it will own
// embedder-specific browser window features.
// Chromium features themselves should not be added to this class, rather to
// BrowserWindowFeatures directly.
class EmbedderBrowserWindowFeatures {
 public:
  DECLARE_USER_DATA(EmbedderBrowserWindowFeatures);

  // Constructor is called exactly once to initialize features prior to
  // instantiating BrowserView, to allow the view hierarchy to depend on state
  // in this class.
  explicit EmbedderBrowserWindowFeatures(BrowserWindowInterface* browser);
  ~EmbedderBrowserWindowFeatures();

  static EmbedderBrowserWindowFeatures* From(BrowserWindowInterface* browser);

  // Called exactly once to initialize features. This is called prior to
  // instantiating BrowserView, to allow the view hierarchy to depend on state
  // in this class.
  void Init(BrowserWindowInterface* browser);

  // Called exactly once to initialize features that depend on the window object
  // being created.
  void InitPostWindowConstruction(BrowserWindowInterface* browser);

  // Called exactly once to initialize features that depend on the view
  // hierarchy in BrowserView.
  void InitPostBrowserViewConstruction(BrowserView* browser_view);

  // Called exactly once to tear down state that depends on the window object.
  void TearDownPreBrowserWindowDestruction();

  // The Space-aware command bar model for this window, or null when the
  // kCloudChromeCommandBar feature is off or the window must keep stock
  // new-tab behavior (off-the-record, non-normal, or no Space service).
  cloud_chrome::command_bar::CommandBarService* command_bar_service() {
    return command_bar_service_.get();
  }

 private:
  // Registers this instance on the window's unowned user data host, so
  // EmbedderBrowserWindowFeatures::From() resolves it for this window.
  // Declared first so it outlives the members below (destroyed last), and the
  // window never exposes a half-torn-down holder.
  ui::ScopedUnownedUserData<EmbedderBrowserWindowFeatures>
      scoped_data_holder_;
  // Embedder-specific feature members:
  std::unique_ptr<cloud_chrome::command_bar::CommandBarService>
      command_bar_service_;
  // The views host of the command bar; null until the BrowserView exists and
  // whenever command_bar_service_ is null. Destroyed before the service.
  std::unique_ptr<cloud_chrome::views_ui::CommandBarHost> command_bar_host_;
  // The window; valid from Init() until teardown.
  raw_ptr<BrowserWindowInterface> browser_ = nullptr;
};

#endif  // CHROME_BROWSER_UI_BROWSER_WINDOW_PUBLIC_EMBEDDER_BROWSER_WINDOW_FEATURES_H_
