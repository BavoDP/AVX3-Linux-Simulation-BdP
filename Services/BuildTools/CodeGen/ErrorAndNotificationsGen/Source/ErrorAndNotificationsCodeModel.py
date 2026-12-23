"""The corresponding code model to a 'ErrorAndNotificationsModel'. Parses the model into
    a friendlier model for pushing through a template."""

import ErrorAndNotificationsModel as Model
import NotificationDatabaseModel
from TypeHelpers import try_get_enum
from TemplateHelpers import make_codename
from TypesCodeModel import Enum

class Error:
    def __init__(self, name: str, id: str, cycler: str, component: str):
        self.name = name
        self.id = id
        # Note that in the model 'cycler' and 'component' are properties of ErrorGroup
        # but in the code model they are properties of Error.
        # That is intentional: we want to enforce that all errors in a group
        # have the same cycler type and component, but for the code-model it's more convenient to
        # have it as a property on Error
        self.cycler = cycler
        self.component = component
        # Nested Dictionary of fault origin -> fault flag -> [fault entry,..]
        self.faults = {}
        # Nested Dictionary of condition origin -> [condition entry,..]
        self.conditions = {}
        # Nested Dictionary of function origin -> [function entry,..]
        self.functions = {}
        # Nested Dictionary of mask origin -> fault flag -> [fault entry,..]
        self.fault_masks = {}
        # Nested Dictionary of mask origin -> [fault flag,..] (just the type, not any specific entry)
        self.other_checked_fault_masks = {}
        # Nested Dictionary of mask origin -> path -> fault flag -> [fault entry,..]
        self.subcomponent_fault_masks = {}
        # Nested Dictionary of mask origin -> [function entry,..]
        self.function_fault_masks = {}
        self.origins: "set[str]" = set()

    def has_any_masks(self):
        return self.fault_masks or\
               self.other_checked_fault_masks or\
               self.subcomponent_fault_masks or\
               self.function_fault_masks

class ErrorGroup:
    def __init__(self, name: str, cycler: str, use_local_error_subcode: bool):
        self.name = name
        self.cycler = cycler
        self.use_local_error_subcode = use_local_error_subcode
        self.errors: "list[Error]" = []
        # Dictionary of fault origin -> bool
        self.relevant_to_origin = {}
        self.has_faults = {}
        # Dictionary of fault origin -> bool
        self.has_conditions = {}
        # Dictionary of fault origin -> bool
        self.has_functions = {}

class ErrorMap:
    def __init__(self, name:str, cache_T: str, error_page_T: str):
        self.name = name
        self.cache_T = cache_T
        self.error_page_T = error_page_T
        # Dictionary of origin -> include path
        self.includes = {}
        # Dictionary of origin -> namespace
        self.usings = {}
        self.groups: "list[ErrorGroup]" = []
        self.errors: "list[Error]" = []
        self.origins: "list[str]" = []

    def find_error(self, id) -> Error:
        error = next((e for e in self.errors if e.id == id), None)
        assert error is not None, f'Failed to find Error with ID: {id}'
        return error

class Notification:
    def __init__(self, id: str, component: str, errors: "list[Error]", is_ack_required: bool, level: str,
                 subcode_decoder: str = None, reset_is_supported: bool = None):
        self.id = id
        self.errors = errors
        self.component = component
        self.is_ack_required = is_ack_required
        self.level = level
        self.subcode_decoder = subcode_decoder or None
        self.reset_is_supported = reset_is_supported

class NotificationMap:
    def __init__(self, name:str, includes: "list[str]"=[], usings: "list[str]"=[], default_subcode_decoder: str = None):
        self.name = name
        self.includes = includes
        self.usings = usings
        self.notifications: "list[Notification]" = []
        self.default_subcode_decoder = default_subcode_decoder or None

class CodeModel:
    def __init__(self, error_map: ErrorMap, notification_map: NotificationMap, error_T: str,
                 error_to_notification_map: 'dict[str, Notification]'):
        self.error_map = error_map
        self.notification_map = notification_map
        self.error_T = error_T
        self.error_to_notification_map = error_to_notification_map

def _clean_str(value: str):
    return value.replace(' ','').lower()

def parse_error_map(modelMap: Model.ErrorMap, error_enum: Enum, type_docs:{}) -> ErrorMap:
    # Make a list of all the errors we have defined
    # sum is used here to flatten the list
    all_errors : "list[Model.Error]" = sum( [ g.errors for g in modelMap.groups ], [] )
    all_error_ids = [ _clean_str(str(e.id)) for e in all_errors ]

    # Check that there are no duplicates and that all entries of the ErrorID type have a definition
    seen_error_ids = set()
    duplicates = {error for error in all_error_ids if error in seen_error_ids or seen_error_ids.add(error)}
    if len(duplicates) > 0:
        raise ValueError(f"The passed errorAndNotificationMap contains duplicate error definitions: {duplicates}")
    for entry in error_enum.entries:
        if entry.codename not in ['None', 'TooManyErrors', 'Count'] and not _clean_str(entry.name) in all_error_ids:
            raise ValueError(f"Missing definition for {entry.codename}")

    error_map = ErrorMap(make_codename(modelMap.name),
                         make_codename(modelMap.cacheT),
                         make_codename(modelMap.errorPageT))
    for include in modelMap.includes:
        error_map.includes.setdefault(include.origin, []).append(include.path)

    for using in modelMap.usings:
        error_map.usings.setdefault(using.origin, []).append(using.namespace)

    origins = set()
    for modelGroup in modelMap.groups:
        group = ErrorGroup(make_codename(modelGroup.name),
                           make_codename(modelGroup.cycler) if modelGroup.cycler != '' else '',
                           modelGroup.cycler == '')
        for modelError in modelGroup.errors:
            if len(modelError.faults) == 0 and len(modelError.conditions) == 0 and len(modelError.functions) == 0 and not modelGroup.deprecated:
                raise ValueError(f"{modelError.id}: Must specify some way of checking this error! ")

            error = Error(modelError.id,
                          make_codename(modelError.id),
                          make_codename(modelGroup.cycler) if modelGroup.cycler != '' else '',
                          make_codename(modelError.component) if modelError.component != '' else make_codename(modelGroup.defaultComponent))

            # Create the set of origins first, so we can validate any masks against it.
            # DON'T force capitalization when making code-names - make us write exactly what we want...
            # We're big boys now, we should be able to get it right...
            error.origins = set([make_codename(fault.origin, False) for fault in modelError.faults] +
                                [make_codename(condition.origin, False) for condition in modelError.conditions] +
                                [make_codename(function.origin, False) for function in modelError.functions] +
                                [make_codename(mask.origin, False) for mask in modelError.masks])

            origins.update(error.origins)

            for fault in modelError.faults:
                origin = make_codename(fault.origin, False)
                group.relevant_to_origin[origin] = True
                group.has_faults[origin] = True
                faultT = make_codename(fault.faultT, False)
                faultID = make_codename(fault.id, False)
                error.faults.setdefault(origin, {})
                error.faults[origin].setdefault(faultT, [])
                error.faults[origin][faultT].append(faultID)
            for condition in modelError.conditions:
                origin = make_codename(condition.origin, False)
                group.relevant_to_origin[origin] = True
                group.has_conditions[origin] = True
                name = make_codename(condition.name, False)
                error.conditions.setdefault(origin, [])
                error.conditions[origin].append(name)
            for function in modelError.functions:
                origin = make_codename(function.origin, False)
                group.relevant_to_origin[origin] = True
                group.has_functions[origin] = True
                name = make_codename(function.name, False)
                error.functions.setdefault(origin, [])
                error.functions[origin].append(name)
            for mask in modelError.masks:
                origin = make_codename(mask.origin, False)
                if origin not in error.origins:
                    raise ValueError(f"{modelError.id}: A mask with origin='{origin}' will have no effect, as there are no {origin} faults or conditions!\n\
                                     Valid origins={error.origins}")
                group.relevant_to_origin[origin] = True

                if mask.method == "Fault":
                    faultT = make_codename(mask.faultT, False)
                    faultID = make_codename(mask.id, False)
                    error.fault_masks.setdefault(origin, {})
                    error.fault_masks[origin].setdefault(faultT, [])
                    error.fault_masks[origin][faultT].append(faultID)
                if mask.method == "OtherCheckedFault":
                    faultT = make_codename(mask.faultT, False)
                    # In most cases, masks apply to the same component as the error, so we default to the cycler as the path:
                    path = make_codename(mask.path, False) if mask.path != '' else make_codename(modelGroup.cycler)
                    error.other_checked_fault_masks.setdefault(origin, {})
                    error.other_checked_fault_masks[origin].setdefault(path, [])
                    error.other_checked_fault_masks[origin][path].append(faultT)
                elif mask.method == "SubcomponentFault":
                    faultT = make_codename(mask.faultT, False)
                    path = make_codename(mask.path, False)
                    faultID = make_codename(mask.id, False)
                    error.subcomponent_fault_masks.setdefault(origin, {})
                    error.subcomponent_fault_masks[origin].setdefault(path, {})
                    error.subcomponent_fault_masks[origin][path].setdefault(faultT, [])
                    error.subcomponent_fault_masks[origin][path][faultT].append(faultID)
                elif mask.method == "Function":
                    path = make_codename(mask.path, False)
                    error.function_fault_masks.setdefault(origin, [])
                    error.function_fault_masks[origin].append(path)
                else:
                    # Should already be validated at the Model level, nothing to do here
                    pass

            group.errors.append(error)
            error_map.errors.append(error)
        error_map.origins = sorted(origins)
        error_map.groups.append(group)

    return error_map

def parse_notification_map(modelMap: Model.NotificationMap,
                           notification_enum: Enum,
                           errors: "list[Error]",
                           notifications: NotificationDatabaseModel.Document=None) -> NotificationMap:

    default_subcode_decoder = make_codename(modelMap.defaultSubCodeDecoder) if modelMap.defaultSubCodeDecoder else None
    notification_map = NotificationMap(make_codename(modelMap.name), default_subcode_decoder=default_subcode_decoder)
    notification_entries = [n.codename for n in notification_enum.entries]

    for modelNotification in modelMap.notifications:
        codename = make_codename(modelNotification.id)
        # Ensure this notification exists
        if not codename in notification_entries:
            raise ValueError(f"Notification type {notification_enum.name} has no entry {modelNotification.id}")
        # Check that all the associated errors exist in the main error list and have the same component type
        components = set()
        triggering_errors = []
        for triggering_error in modelNotification.errors:
            id = make_codename(triggering_error.id)
            try:
                error = next(e for e in errors if e.id == id)
            except StopIteration:
                raise ValueError(f"Notification {modelNotification.id} references unknown error {triggering_error.id}")
            components.add(error.component)
            triggering_errors.append(error)
        if not len(components) == 1:
            raise ValueError(f"Multiple components in notification {modelNotification.id} - all errors must have the same component type. " +
                             f"Components are {', '.join(components)} ")

        level = None
        reset_is_supported = None
        if notifications is not None:
            # If we've passed the NotificationDatabaseModel, then fetch the level directly from there
            try:
                db_notification = notifications.all_notifications[modelNotification.id]
            except KeyError:
                raise Exception(f'Notification ID {modelNotification.id} was not found in NotificationDatabase')
            level = db_notification.data.level
            reset_is_supported = db_notification.data.resetIsSupported

        notification = Notification(codename, components.pop(),
                                    triggering_errors, modelNotification.isAckRequired, level,
                                    subcode_decoder=modelNotification.subCodeDecoder,
                                    reset_is_supported=reset_is_supported)
        notification_map.notifications.append(notification)

    return notification_map

def generate_error_to_notification_map(notification_map: NotificationMap) -> 'dict[str, Notification]':
    '''Generates a mapping from Error ID back to Notification.'''
    error_to_notification_map = {}
    for notification in notification_map.notifications:
        for error in notification.errors:
            if error.id in error_to_notification_map:
                # We error here because we assume that each error is only speficied once in the notification map.
                # Note that the EHDU assumes that each error only maps to one notification, which is used when associating
                # Errors to Alarms.
                raise Exception(f'Error {error.id} was specified multiple times in notification map')
            error_to_notification_map[error.id] = notification
    return error_to_notification_map

def parse(model : Model.Document,
          types={},
          type_docs={},
          notifications: NotificationDatabaseModel.Document=None) -> CodeModel:

    modelMap = model.errorAndNotificationMap

    # Find the Notification ID Enum model
    error_enum = try_get_enum(modelMap.errorT, type_docs)
    if error_enum is None:
        raise ValueError(f"Cannot find type {modelMap.errorT} - ensure you are passing the required Types definitions")

    # Find the Notification ID Enum model
    notification_enum = try_get_enum(modelMap.notificationT, type_docs)
    if notification_enum is None:
        raise ValueError(f"Cannot find type {modelMap.notificationT} - ensure you are passing the required Types definitions")

    error_map = parse_error_map(modelMap.errorMap, error_enum, type_docs)
    notification_map = parse_notification_map(modelMap.notificationMap, notification_enum, error_map.errors, notifications)
    error_to_notification_map = generate_error_to_notification_map(notification_map)

    return CodeModel( error_map, notification_map, error_enum.codename, error_to_notification_map)
