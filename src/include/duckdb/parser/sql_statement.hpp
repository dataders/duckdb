//===----------------------------------------------------------------------===//
//                         DuckDB
//
// duckdb/parser/sql_statement.hpp
//
//
//===----------------------------------------------------------------------===//

#pragma once

#include "duckdb/common/identifier.hpp"
#include "duckdb/common/enums/statement_type.hpp"
#include "duckdb/common/exception.hpp"
#include "duckdb/common/printer.hpp"
#include "duckdb/common/named_parameter_map.hpp"
#include "duckdb/common/query_location.hpp"

namespace duckdb {

//! SQLStatement is the base class of any type of SQL statement.
class SQLStatement {
public:
	static constexpr const StatementType TYPE = StatementType::INVALID_STATEMENT;

public:
	explicit SQLStatement(StatementType type) : type(type) {
	}
	virtual ~SQLStatement() {
	}

	//! The statement type
	StatementType type;
	//! The source location of the statement within the query string
	QueryLocation stmt_location = QueryLocation(0, 0);
	//! The map of named parameter to param index
	identifier_map_t<idx_t> named_param_map;
	//! Whether the statement contains any anonymous (? or $N) parameters
	bool has_anonymous_parameters = false;
	//! The query text that corresponds to this SQL statement
	string query;
	//! The full query string this statement was parsed from, shared by all statements of that string (may be null).
	//! Expression/table-ref locations are offsets into it, so errors are rendered against it: `query` is only the
	//! statement's own slice (it starts at the first token and excludes leading comments).
	shared_ptr<const string> source_query;
	//! The offset of `query` within `source_query`
	idx_t source_offset = 0;

protected:
	SQLStatement(const SQLStatement &other) = default;

public:
	//! The text that locations in this statement's errors index into: the full source query if `query` is still the
	//! slice of it that this statement was parsed from, otherwise `query`.
	shared_ptr<const string> GetErrorQuery() const {
		if (source_query && source_offset <= source_query->size() &&
		    source_query->compare(source_offset, query.size(), query) == 0) {
			return source_query;
		}
		return make_shared_ptr<const string>(query);
	}
	virtual string ToString() const = 0;
	//! Create a copy of this SelectStatement
	DUCKDB_API virtual unique_ptr<SQLStatement> Copy() const = 0;

public:
public:
	template <class TARGET>
	TARGET &Cast() {
		if (type != TARGET::TYPE && TARGET::TYPE != StatementType::INVALID_STATEMENT) {
			InternalException::Throw("Failed to cast statement to type - statement type mismatch");
		}
		return reinterpret_cast<TARGET &>(*this);
	}

	template <class TARGET>
	const TARGET &Cast() const {
		if (type != TARGET::TYPE && TARGET::TYPE != StatementType::INVALID_STATEMENT) {
			InternalException::Throw("Failed to cast statement to type - statement type mismatch");
		}
		return reinterpret_cast<const TARGET &>(*this);
	}
};
} // namespace duckdb
