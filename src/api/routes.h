// The route table: which handler runs for each method and path. The server
// wiring reads this table to register the routes.
#ifndef SRC_API_ROUTES_H_
#define SRC_API_ROUTES_H_

#include <vector>

#include "api/api_types.h"
#include "core/registration_service.h"

// Every route the service answers.
const std::vector<Route>& RouteTable();

#endif  // SRC_API_ROUTES_H_
