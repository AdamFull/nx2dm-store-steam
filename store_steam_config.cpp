#include "store_steam/store_steam_config.h"

#include "core/foundation/diagnostics/log.h"
#include "core/foundation/serialization/async_documents.h"
#include "store/store_id.h"

namespace nxm::store_steam {
namespace {

const nx::log::Category log_store_steam = nx::log::category("store_steam");

} // namespace

std::optional<ServiceConfig> load_project_config(nx::vfs::AsyncIoService &io,
                                                 const nx::string_view path) {
  // Its cooked form where there is one, as a Shipping build has.
  const auto parsed = nx::ini::load(io, path).get();
  if (!parsed) {
    const nx::ini::LoadError &error = parsed.error();
    if (error.kind == nx::ini::LoadErrorKind::Invalid)
      nx::logw(log_store_steam, "config: {}:{}:{}: {}", path, error.parse.line,
               error.parse.column, error.message());
    else if (error.kind != nx::ini::LoadErrorKind::NotFound)
      nx::logw(log_store_steam, "config: could not read '{}': {}", path,
               error.message());
    return {};
  }

  const nx::string *const app_id_text = parsed->find("store_steam", "app_id");
  if (app_id_text == nullptr) {
    nx::logw(log_store_steam, "config: '{}' is missing [store_steam] app_id",
              path);
    return {};
  }

  ServiceConfig config;
  if (!nxm::store::parse_id(app_id_text->view(), config.app_id)) {
    nx::logw(log_store_steam,
              "config: '{}' [store_steam] app_id '{}' is not a positive integer",
              path, *app_id_text);
    return {};
  }

  return config;
}
}
