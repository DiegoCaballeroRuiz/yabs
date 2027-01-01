#include "BuildConfig.h"

using namespace yabs;

BuildConfig::BuildConfig(const std::string& name) 
    : id(dependency_graph.size()), name(name),
    language_version(), src_dirs(), include_dirs(), lib_dirs(),
    output_type(), output_name(), output_dir(), preferred_compiler()
{
    dependency_graph.push_back(DependencyNode{this, {}});
}

std::string_view BuildConfig::get_name() {
    return name;
}

std::string_view get_name();
void BuildConfig::add_dependency(const BuildConfig* unit) {
    dependency_graph[id].dependencies.push_back(unit->id);
}
