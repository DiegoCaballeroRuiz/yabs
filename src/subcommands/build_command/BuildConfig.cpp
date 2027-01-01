#include "BuildConfig.h"
#include <cstddef>

using namespace yabs;

BuildConfig::BuildConfig(const std::string& name) 
    : id(dependency_graph.size()), name(name),
    language_version(), src_dirs(), include_dirs(), lib_dirs(),
    output_type(), output_name(), output_dir(), preferred_compiler()
{
    dependency_graph.push_back(DependencyNode{this, {}});
}

const std::string& BuildConfig::get_name() const {
    return name;
}

std::size_t BuildConfig::get_id() const {
    return id;
}

void BuildConfig::add_dependency(std::size_t dependency_id) {
    dependency_graph[id].dependencies.push_back(dependency_id);
}
