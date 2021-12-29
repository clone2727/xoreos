/* xoreos - A reimplementation of BioWare's Aurora engine
 *
 * xoreos is the legal property of its developers, whose names
 * can be found in the AUTHORS file distributed with this source
 * distribution.
 *
 * xoreos is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License
 * as published by the Free Software Foundation; either version 3
 * of the License, or (at your option) any later version.
 *
 * xoreos is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with xoreos. If not, see <http://www.gnu.org/licenses/>.
 */

// Inspired by ScummVM's config file and manager code

/** @file
 *  A class storing a basic configuration file.
 */

#ifndef COMMON_CONFIGFILE_H
#define COMMON_CONFIGFILE_H

#include <map>
#include <list>
#include <memory>
#include <string>

#include <boost/noncopyable.hpp>

#include "src/common/string.h"

namespace Common {

class SeekableReadStream;
class WriteStream;

class ConfigFile;

/** Accessor for a domain (section) in a config file. */
class ConfigDomain {
public:
	ConfigDomain(const std::string &name);
	~ConfigDomain();

	const std::string &getName() const;

	bool hasKey(const std::string &key) const;

	bool getKey(const std::string &key, std::string &value) const;

	// Specialized getters
	std::string getString(const std::string &key, const std::string &def = ""   ) const;
	bool        getBool  (const std::string &key,       bool         def = false) const;
	int         getInt   (const std::string &key,       int          def = 0    ) const;
	uint        getUint  (const std::string &key,       uint         def = 0    ) const;
	double      getDouble(const std::string &key,       double       def = 0.0  ) const;

	void setKey(const std::string &key, const std::string &value);

	// Specialized setters
	void setString(const std::string &key, const std::string &value);
	void setBool  (const std::string &key,       bool         value);
	void setInt   (const std::string &key,       int          value);
	void setUint  (const std::string &key,       uint         value);
	void setDouble(const std::string &key,       double       value);

	bool removeKey(const std::string &key);

	bool renameKey(const std::string &oldName, const std::string &newName);

	/** Add the keys of another domain.
	 *
	 *  @param domain The domain to add.
	 *  @param clobber Overwrite existing values?
	 */
	void set(const ConfigDomain &domain, bool clobber = true);

private:
	/** A string->string map, case insensitive. */
	typedef std::map<std::string, std::string, String::iless> StringIMap;

	/** A line in the config domain. */
	struct Line {
		StringIMap::const_iterator key; ///< Pointer to the key/value pair.
		std::string comment;                ///< Line comment.
	};

	typedef std::list<Line> LineList;

	std::string _name;

	LineList   _lines; ///< The lines of the config domain.
	StringIMap _keys;  ///< The key/value pairs of the config domain.

	std::string _comment;  ///< Comment on the same line as the domain definition.
	std::string _prologue; ///< Comment directly above the domain.

	friend class ConfigFile;
};

/**
 * This class allows reading/writing INI style config files.
 * It is used by the ConfigManager for storage, but can also
 * be used by other code if it needs to read/write custom INI
 * files.
 *
 * Lines starting with a '#' are ignored (i.e. treated as comments).
 * Some effort is made to preserve comments, though.
 */
class ConfigFile : boost::noncopyable {
public:
	typedef std::list<std::unique_ptr<ConfigDomain>> DomainList;

	ConfigFile();
	~ConfigFile();

	/**
	 * Check whether the given string is a valid section or key name.
	 * For that, it must only consist of letters, numbers, dashes and
	 * underscores. In particular, "#", "=", "[", "]" are not valid!
	 */
	static bool isValidName(const std::string &name);

	/** Reset everything stored in this config file. */
	void clear();

	void load(SeekableReadStream &stream);
	void save(WriteStream &stream) const;

	bool hasDomain(const std::string &name) const;

	const DomainList &getDomains() const;

	ConfigDomain *getDomain(const std::string &name);
	const ConfigDomain *getDomain(const std::string &name) const;

	ConfigDomain *addDomain(const std::string &name);

	bool removeDomain(const std::string &name);

	bool renameDomain(const std::string &oldName, const std::string &newName);

private:
	typedef std::map<std::string, ConfigDomain *, Common::String::iless> DomainMap;

	DomainList _domainList; ///< List of domains in order.
	DomainMap  _domainMap;  ///< Domains indexed by name.

	std::string _prologue; ///< Comments on top of the file.
	std::string _epilogue; ///< Comments at the bottom of the file.

	// Loading helpers
	void parseConfigLine(const std::string &line, std::string &domainName,
			std::string &key, std::string &value, std::string &comment, int lineNumber);
	void addDomainKey(ConfigDomain &domain, const std::string &key,
		const std::string &value, const std::string &comment, int lineNumber);
	void addDomain(ConfigDomain *domain, int lineNumber);
};

} // End of namespace Common

#endif // COMMON_CONFIGFILE_H
