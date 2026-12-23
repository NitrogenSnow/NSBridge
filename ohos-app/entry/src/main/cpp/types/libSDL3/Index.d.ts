import { abilityAccessCtrl, UIAbility } from '@kit.AbilityKit';
import { i18n } from '@kit.LocalizationKit';
import { inputMethod } from '@kit.IMEKit';
import pointer from '@ohos.multimodalInput.pointer';

export const provideArkTSObjects: (
    ability: UIAbility,
    atManager: abilityAccessCtrl.AtManager,
    locale: typeof i18n.System,
    pointerSetter: typeof pointer.setPointerVisibleSync,
    imeController: inputMethod.InputMethodController
) => void;
