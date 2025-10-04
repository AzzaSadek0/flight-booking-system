#include "database.h"
#include <iostream>
#include <sstream>
#include <vector>

Database::Database() {
}

Database::~Database() {
    disconnect();
}

bool Database::connect(const std::string& connectionString) {
    disconnect();

    SQLRETURN ret;

    ret = SQLAllocHandle(SQL_HANDLE_ENV, SQL_NULL_HANDLE, &hEnv);
    if (!SQL_SUCCEEDED(ret)) {
        std::cerr << "Failed to allocate environment handle\n";
        return false;
    }

    ret = SQLSetEnvAttr(hEnv, SQL_ATTR_ODBC_VERSION, (void*)SQL_OV_ODBC3, 0);
    if (!SQL_SUCCEEDED(ret)) {
        std::cerr << "Failed to set ODBC version\n";
        SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
        return false;
    }

    ret = SQLAllocHandle(SQL_HANDLE_DBC, hEnv, &hDbc);
    if (!SQL_SUCCEEDED(ret)) {
        std::cerr << "Failed to allocate connection handle\n";
        SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
        return false;
    }

    SQLCHAR outConnStr[1024];
    SQLSMALLINT outConnStrLen;

    ret = SQLDriverConnectA(hDbc, NULL, (SQLCHAR*)connectionString.c_str(), SQL_NTS,
                           outConnStr, sizeof(outConnStr), &outConnStrLen, SQL_DRIVER_COMPLETE);
    if (SQL_SUCCEEDED(ret) || ret == SQL_SUCCESS_WITH_INFO) {
        connected = true;
        return true;
    }

    // Print ODBC diagnostics for connection failure
    SQLCHAR sqlState[6];
    SQLINTEGER nativeError;
    SQLCHAR messageText[1024];
    SQLSMALLINT textLength;
    SQLGetDiagRecA(SQL_HANDLE_DBC, hDbc, 1, sqlState, &nativeError, messageText, sizeof(messageText), &textLength);
    std::cerr << "ODBC connect failed: SQLSTATE=" << (char*)sqlState << " native=" << nativeError << " msg=" << (char*)messageText << std::endl;

    SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
    hDbc = SQL_NULL_HDBC;
    SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
    hEnv = SQL_NULL_HENV;
    return false;
}

void Database::disconnect() {
    if (hDbc != SQL_NULL_HDBC) {
        SQLDisconnect(hDbc);
        SQLFreeHandle(SQL_HANDLE_DBC, hDbc);
        hDbc = SQL_NULL_HDBC;
    }
    if (hEnv != SQL_NULL_HENV) {
        SQLFreeHandle(SQL_HANDLE_ENV, hEnv);
        hEnv = SQL_NULL_HENV;
    }
    connected = false;
}

bool Database::executeNonQuery(const std::string& sql) {
    if (!connected) return false;

    SQLHSTMT hStmt = SQL_NULL_HSTMT;
    SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);
    if (!SQL_SUCCEEDED(ret)) return false;

    ret = SQLExecDirectA(hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);

    if (!SQL_SUCCEEDED(ret)) {
        SQLCHAR sqlState[6];
        SQLINTEGER nativeError;
        SQLCHAR messageText[1024];
        SQLSMALLINT textLength;
        SQLGetDiagRecA(SQL_HANDLE_STMT, hStmt, 1, sqlState, &nativeError, messageText, sizeof(messageText), &textLength);
        std::cerr << "ODBC executeNonQuery failed: SQLSTATE=" << (char*)sqlState << " native=" << nativeError << " msg=" << (char*)messageText << std::endl;
    }

    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
    return SQL_SUCCEEDED(ret) || ret == SQL_SUCCESS_WITH_INFO;
}

std::vector<std::vector<std::string>> Database::executeQuery(const std::string& sql) {
    std::vector<std::vector<std::string>> rows;
    if (!connected) return rows;

    SQLHSTMT hStmt = SQL_NULL_HSTMT;
    SQLRETURN ret = SQLAllocHandle(SQL_HANDLE_STMT, hDbc, &hStmt);
    if (!SQL_SUCCEEDED(ret)) return rows;

    ret = SQLExecDirectA(hStmt, (SQLCHAR*)sql.c_str(), SQL_NTS);
    if (!SQL_SUCCEEDED(ret)) {
        SQLCHAR sqlState[6];
        SQLINTEGER nativeError;
        SQLCHAR messageText[1024];
        SQLSMALLINT textLength;
        SQLGetDiagRecA(SQL_HANDLE_STMT, hStmt, 1, sqlState, &nativeError, messageText, sizeof(messageText), &textLength);
        std::cerr << "ODBC executeQuery failed: SQLSTATE=" << (char*)sqlState << " native=" << nativeError << " msg=" << (char*)messageText << std::endl;
        SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
        return rows;
    }

    SQLSMALLINT columns = 0;
    SQLNumResultCols(hStmt, &columns);

    while (true) {
        ret = SQLFetch(hStmt);
        if (ret == SQL_NO_DATA) break;
        if (!SQL_SUCCEEDED(ret)) break;

        std::vector<std::string> row;
        for (SQLUSMALLINT i = 1; i <= columns; ++i) {
            SQLCHAR buf[1024];
            SQLLEN indicator = 0;
            ret = SQLGetData(hStmt, i, SQL_C_CHAR, buf, sizeof(buf), &indicator);
            if (SQL_SUCCEEDED(ret) || ret == SQL_SUCCESS_WITH_INFO) {
                if (indicator == SQL_NULL_DATA) row.emplace_back("NULL");
                else row.emplace_back((char*)buf);
            } else {
                row.emplace_back("");
            }
        }
        rows.push_back(row);
    }

    SQLFreeHandle(SQL_HANDLE_STMT, hStmt);
    return rows;
}
